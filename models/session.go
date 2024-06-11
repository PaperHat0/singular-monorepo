package models

import (
	"time"

	"github.com/google/uuid"
)

const (
	StatusPending = "pending"
	StatusDone    = "done"
)

type Session struct {
	ID           uuid.UUID     `json:"id"`
	BillingID    uuid.UUID     `json:"billing_id"`
	Psychologist *Psychologist `json:"psychologist"`
	Customer     *Customer     `json:"customer"`
	Date         time.Time     `json:"date"`
	Office       string        `json:"office"`
	Status       string        `json:"status"`
}

func NewSession(date time.Time, office string, psychologist *Psychologist, customer *Customer) *Session {
	return &Session{
		ID:           uuid.New(),
		Date:         date,
		Office:       office,
		Psychologist: psychologist,
		Customer:     customer,
		Status:       StatusPending,
	}
}
