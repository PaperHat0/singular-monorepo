package models

import (
	"time"

	"github.com/google/uuid"
)

type Billing struct {
	ID          uuid.UUID  `json:"id"`
	Sessions    []*Session `json:"sessions"`
	TotalPrice  float64    `json:"total_price"`
	PaymentDate time.Time  `json:"payment_date"`
}

func (b *Billing) GetPsychologist() *Psychologist {
	if len(b.Sessions) == 0 {
		return nil
	}
	return b.Sessions[0].Psychologist
}

func (b *Billing) GetCustomer() *Customer {
	return b.Sessions[0].Customer
}

func NewBilling(sessionsAmount int, total float64,
	startDate time.Time, psychologist *Psychologist, customer *Customer, office string,
) *Billing {
	scheduledWeeklySessions := func() (sessions []*Session) {
		for i := 0; i < sessionsAmount; i++ {
			date := startDate.AddDate(0, 0, 7*i)
			sessions = append(sessions, NewSession(date, office, psychologist, customer))
		}
		return sessions
	}
	return &Billing{
		ID:          uuid.New(),
		Sessions:    scheduledWeeklySessions(),
		TotalPrice:  total,
		PaymentDate: time.Now(),
	}
}
