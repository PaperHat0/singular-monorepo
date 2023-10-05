package entity

import (
	"time"

	"github.com/google/uuid"
)

type Billing struct {
	ID                string    `json:"id"`
	Patient           *Patient  `json:"patient"`
	PsychologistEmail string    `json:"psychologist_email"`
	Price             float64   `json:"price"`
	PaymentDate       string    `json:"payment_date"`
	Sessions          []Session `json:"sessions"`
}

type Session struct {
	ID     string `json:"id"`
	Date   string `json:"date"`
	Done   bool   `json:"done"`
	Office int    `json:"office"`
}

func NewBilling(
	psiEmail, patientName, patientNumber, paymentDate, firstSessionDate string,
	sessionsNumber int,
	price float64,
) *Billing {
	return &Billing{
		ID:                uuid.New().String(),
		PsychologistEmail: psiEmail,
		Patient:           NewPatient(patientName, patientNumber, ""),
		PaymentDate:       paymentDate,
		Price:             price,
		Sessions:          setSessions(firstSessionDate, sessionsNumber),
	}
}

func setSessions(firstSessionDate string, quantity int) []Session {
	firstSession, err := time.Parse("02/01/2006 15:04", firstSessionDate)
	if err != nil {
		return nil
	}

	var sessions []Session
	for i := 0; i < quantity; i++ {
		session := Session{
			ID:   uuid.New().String(),
			Date: firstSession.AddDate(0, 0, (7 * i)).Format("02/01/2006 15:04"),
			Done: false,
		}
		sessions = append(sessions, session)
	}

	return sessions
}
