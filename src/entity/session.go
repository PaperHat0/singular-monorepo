package entity

import "time"

type Session struct {
	DateTime time.Time `json:"date"`
	Notes    string    `json:"notes"`
}
