package integrations

import (
	"database/sql"

	"github.com/google/uuid"
	"github.com/thalessathler/singular-monorepo/models"
)

type psychologistStore struct {
	db *sql.DB
}

type psychologistData struct {
	ID         uuid.UUID `db:"id"`
	Name       string    `db:"name"`
	Phone      string    `db:"phone"`
	PaymentKey string    `db:"payment_key"`
}

func (p *psychologistStore) GetByID(id uuid.UUID) (*models.Psychologist, error) {
	psychologist := &psychologistData{}

	err := p.db.QueryRow("SELECT id, name, phone, payment_key FROM psychologists WHERE id = ?", id).
		Scan(&psychologist.ID, &psychologist.Name, &psychologist.Phone, &psychologist.PaymentKey)
	if err != nil {
		return nil, err
	}

	return &models.Psychologist{
		ID:         psychologist.ID,
		Name:       psychologist.Name,
		Phone:      psychologist.Phone,
		PaymentKey: psychologist.PaymentKey,
	}, nil
}

func (p *psychologistStore) Create(psychologist *models.Psychologist) error {
	tx, err := p.db.Begin()
	if err != nil {
		return err
	}
	_, err = tx.Exec("INSERT INTO psychologists (id, name, phone, payment_key) VALUES (?, ?, ?, ?)",
		psychologist.ID, psychologist.Name, psychologist.Phone, psychologist.PaymentKey)
	if err != nil {
		return err
	}
	return tx.Commit()
}

func (p *psychologistStore) GetAll() ([]*models.Psychologist, error) {
	psychologists := []*models.Psychologist{}
	rows, err := p.db.Query("SELECT id, name, phone, payment_key FROM psychologists")
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	for rows.Next() {
		psychologist := &psychologistData{}
		err = rows.Scan(&psychologist.ID, &psychologist.Name, &psychologist.Phone, &psychologist.PaymentKey)
		if err != nil {
			return nil, err
		}
		psychologists = append(psychologists, &models.Psychologist{
			ID:         psychologist.ID,
			Name:       psychologist.Name,
			Phone:      psychologist.Phone,
			PaymentKey: psychologist.PaymentKey,
		})
	}
	return psychologists, nil
}
