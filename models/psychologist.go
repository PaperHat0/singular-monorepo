package models

import "github.com/google/uuid"

type Psychologist struct {
	ID         uuid.UUID `json:"id"`
	Name       string    `json:"name"`
	Phone      string    `json:"phone"`
	PaymentKey string    `json:"payment_key"`
}

func NewPsychologist(name, phone, paymentKey string) *Psychologist {
	return &Psychologist{
		ID:         uuid.New(),
		Name:       name,
		Phone:      phone,
		PaymentKey: paymentKey,
	}
}
