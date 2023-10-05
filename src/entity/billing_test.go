package entity

import (
	"fmt"
	"testing"
	"time"
)

func TestSetSessions(t *testing.T) {
	day := "02/01/2006 09:00"
	fmt.Println(time.Now().Format("02/01/2006 15:04"))
	sessions := setSessions(day, 3)
	if sessions[0].Date != day {
		t.Errorf("Expected %s, got %s", day, sessions[0].Date)
	}
	if sessions[1].Date != "09/01/2006 09:00" {
		t.Errorf("Expected %s, got %s", day, sessions[1].Date)
	}
	if sessions[2].Date != "16/01/2006 09:00" {
		t.Errorf("Expected %s, got %s", day, sessions[2].Date)
	}
}
