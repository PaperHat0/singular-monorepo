package entity

import "github.com/google/uuid"

type Psi struct {
	ID                 string
	Name               string
	Phone              string
	RegistrationNumber string
	Email              string
	PaymentNumber      string
}

func NewPsi(name, phone, registrationNumber, email, paymentNumber string) (*Psi, error) {
	return &Psi{
		ID:                 uuid.New().String(),
		Name:               name,
		Phone:              phone,
		RegistrationNumber: registrationNumber,
		Email:              email,
		PaymentNumber:      paymentNumber,
	}, nil
}
