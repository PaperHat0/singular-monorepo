package models

import "testing"

func Test_GetPsychologist(t *testing.T) {
	t.Run("Should return the first psy on the sessions",
		func(t *testing.T) {
			returnedPsychologist := &Psychologist{Name: "John Doe"}
			billing := &Billing{Sessions: []*Session{{Psychologist: returnedPsychologist}}}
			psychologist := billing.GetPsychologist()
			if psychologist != returnedPsychologist {
				t.Errorf("Expected %v, got %v", returnedPsychologist, psychologist)
			}
		})
	t.Run("Should return nil if there are no sessions",
		func(t *testing.T) {
			billing := &Billing{}
			psychologist := billing.GetPsychologist()
			if psychologist != nil {
				t.Errorf("Expected %v, got %v", nil, psychologist)
			}
		})
	t.Run("Should return nil if first sessions doesnt have a psychologist",
		func(t *testing.T) {
			billing := &Billing{Sessions: []*Session{}}
			psychologist := billing.GetPsychologist()
			if psychologist != nil {
				t.Errorf("Expected %v, got %v", nil, psychologist)
			}
		})
}
