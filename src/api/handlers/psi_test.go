package handlers_test

import (
	"net/http"
	"testing"
)

func TestPsiHandler(t *testing.T) {
	tests := []struct {
		name               string
		given              string
		expected           string
		expectedStatusCode int
	}{
		{
			name:               "when everything goes right",
			given:              "",
			expectedStatusCode: http.StatusCreated,
			expected:           "",
		},
	}

	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			t.Fail()
		})
	}
}
