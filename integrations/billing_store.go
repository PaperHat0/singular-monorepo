package integrations

import (
	"database/sql"
	"time"

	"github.com/google/uuid"
	"github.com/thalessathler/singular-monorepo/models"
)

type billingStore struct {
	db *sql.DB
	*sessionStore
}

func NewBillingStore(db *sql.DB, sessionStore *sessionStore) *billingStore {
	return &billingStore{db, sessionStore}
}

type billingData struct {
	ID          uuid.UUID `db:"id"`
	TotalPrice  float64   `db:"total_price"`
	PaymentDate time.Time `db:"payment_date"`
}

func (b *billingStore) GetByID(id uuid.UUID) (*models.Billing, error) {
	billing := &billingData{}
	err := b.db.QueryRow("SELECT * FROM billings WHERE id = ?", id).Scan(&billing)
	if err != nil {
		return nil, err
	}
	sessions, err := b.GetByBillingID(billing.ID)
	if err != nil {
		return nil, err
	}

	return &models.Billing{
		ID:          billing.ID,
		Sessions:    sessions,
		TotalPrice:  billing.TotalPrice,
		PaymentDate: billing.PaymentDate,
	}, nil
}

func (b *billingStore) Create(billing *models.Billing) error {
	tx, err := b.db.Begin()
	if err != nil {
		return err
	}
	_, err = tx.Exec("INSERT INTO billings (id, total_price, payment_date) VALUES (?, ?, ?)",
		billing.ID, billing.TotalPrice, billing.PaymentDate.Format(time.RFC3339))
	if err != nil {
		return err
	}
	for _, session := range billing.Sessions {
		err = b.createSession(tx, session, billing.ID)
		if err != nil {
			return err
		}
	}
	return tx.Commit()
}

func (b *billingStore) GetAll(active bool) ([]models.Billing, error) {
	query := billingGetAllQuery
	if active {
		query += `
      INNER JOIN sessions 
        ON billings.id = sessions.billing_id
      WHERE sessions.status = 'pending'
    `
	}
	rows, err := b.db.Query(query)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	billings := []models.Billing{}
	for rows.Next() {
		billing := &billingData{}
		err := rows.Scan(&billing.ID, &billing.TotalPrice, &billing.PaymentDate)
		if err != nil {
			return nil, err
		}
		sessions, err := b.GetByBillingID(billing.ID)
		if err != nil {
			return nil, err
		}

		billings = append(billings, models.Billing{
			ID:          billing.ID,
			Sessions:    sessions,
			TotalPrice:  billing.TotalPrice,
			PaymentDate: billing.PaymentDate,
		})
	}
	return billings, nil
}

func (b *billingStore) GetBillsByMonth(month string) ([]*models.Billing, error) {
	query := `SELECT billings.id, billings.total_price, billings.payment_date
    FROM billings 
    WHERE EXTRACT(MONTH FROM payment_date) = ? AND EXTRACT(YEAR FROM payment_date) = EXTRACT(YEAR FROM NOW()) AND EXTRACT(DAY FROM payment_date) > 5
  `
	rows, err := b.db.Query(query, month)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	billings := []*models.Billing{}
	for rows.Next() {
		billing := &billingData{}
		err := rows.Scan(&billing.ID, &billing.TotalPrice, &billing.PaymentDate)
		if err != nil {
			return nil, err
		}
		sessions, err := b.GetByBillingID(billing.ID)
		if err != nil {
			return nil, err
		}
		billings = append(billings, &models.Billing{
			ID:          billing.ID,
			Sessions:    sessions,
			TotalPrice:  billing.TotalPrice,
			PaymentDate: billing.PaymentDate,
		})
	}
	return billings, nil
}

const (
	billingGetAllQuery = `SELECT billings.id, billings.total_price, billings.payment_date
    FROM billings 
  `
)
