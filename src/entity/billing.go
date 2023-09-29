package entity

type Billing struct {
	ID          string    `json:"id,omitempty"`
	UserID      string    `json:"user_id"`
	PatientID   string    `json:"patient_id"`
	Price       float64   `json:"price"`
	Sessions    []Session `json:"sessions"`
	MaxSessions int       `json:"max_sessions"`
}
