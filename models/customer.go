package models

import "github.com/google/uuid"

type Customer struct {
	ID    uuid.UUID `json:"id"`
	Name  string    `json:"name"`
	Phone string    `json:"phone"`
}

func NewCustomer(name, phone string) *Customer {
	return &Customer{
		ID:    uuid.New(),
		Name:  name,
		Phone: phone,
	}
}
