package integrations

import (
	"database/sql"
	"time"

	"github.com/google/uuid"
	"github.com/thalessathler/singular-monorepo/models"
)

type sessionStore struct {
	db *sql.DB
	*psychologistStore
	*customerStore
}

func NewSessionStore(db *sql.DB, psychologistStore *psychologistStore, customerStore *customerStore) *sessionStore {
	return &sessionStore{db, psychologistStore, customerStore}
}

type sessionData struct {
	ID             uuid.UUID `db:"id"`
	CustomerID     uuid.UUID `db:"customer_id"`
	PsychologistID uuid.UUID `db:"psychologist_id"`
	BillindID      uuid.UUID `db:"billing_id"`
	Date           time.Time `db:"date"`
	Office         string    `db:"office"`
	Status         string    `db:"status"`
}

func (s *sessionStore) GetByID(id uuid.UUID) (*models.Session, error) {
	session := &sessionData{}
	err := s.db.QueryRow("SELECT id, customer_id, psychologist_id, date, office, status FROM sessions WHERE id = ?", id).
		Scan(&session.ID, &session.CustomerID, &session.PsychologistID, &session.Date, &session.Office, &session.Status)
	if err != nil {
		return nil, err
	}
	psychologist, err := s.psychologistStore.GetByID(session.PsychologistID)
	if err != nil {
		return nil, err
	}
	customer, err := s.customerStore.GetByID(session.CustomerID)
	if err != nil {
		return nil, err
	}
	return &models.Session{
		ID:           session.ID,
		Psychologist: psychologist,
		Customer:     customer,
		Date:         session.Date,
		Office:       session.Office,
		Status:       session.Status,
	}, nil
}

func (s *sessionStore) GetByBillingID(billingID uuid.UUID) ([]*models.Session, error) {
	sessions := []*models.Session{}
	rows, err := s.db.Query("SELECT id, customer_id, psychologist_id, date, office, status FROM sessions WHERE billing_id = ?", billingID)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	for rows.Next() {
		session := &sessionData{}
		err = rows.Scan(&session.ID, &session.CustomerID, &session.PsychologistID, &session.Date, &session.Office, &session.Status)
		if err != nil {
			return nil, err
		}
		psychologist, err := s.psychologistStore.GetByID(session.PsychologistID)
		if err != nil {
			return nil, err
		}
		customer, err := s.customerStore.GetByID(session.CustomerID)
		if err != nil {
			return nil, err
		}
		sessions = append(sessions, &models.Session{
			ID:           session.ID,
			Psychologist: psychologist,
			Customer:     customer,
			Date:         session.Date,
			Office:       session.Office,
			Status:       session.Status,
		})
	}
	return sessions, nil
}

func (s *sessionStore) createSession(tx *sql.Tx, session *models.Session, billingID uuid.UUID) error {
	_, err := tx.Exec("INSERT INTO sessions (id, customer_id, psychologist_id, billing_id, date, office, status) VALUES (?, ?, ?, ?, ?, ?, ?)",
		session.ID, session.Customer.ID, session.Psychologist.ID, billingID, session.Date, session.Office, session.Status)
	return err
}
