package entity

import "github.com/google/uuid"

type Patient struct {
	ID     string  `json:"id,omitempty"`
	Name   string  `json:"name"`
	Phones []Phone `json:"phones"`
	Email  string  `json:"email,omitempty"`
}

type Phone struct {
	Number string `json:"number"`
	IsMain bool   `json:"isMain"`
	Name   string `json:"name"`
}

func NewPatient(name, phone, email string) *Patient {
	return &Patient{
		ID:    uuid.New().String(),
		Name:  name,
		Email: email,
		Phones: []Phone{
			{
				Number: phone,
				IsMain: true,
				Name:   "Celular",
			},
		},
	}
}
