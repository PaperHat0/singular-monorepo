package usecases

import (
	"time"

	"github.com/google/uuid"
	"github.com/thalessathler/singular-monorepo/models"
)

const (
	OfficeOnline = "online"
	OfficeA      = "officeA"
	OfficeB      = "officeB"
)

type SessionDetails struct {
	NextSessions []*models.Session `json:"next_sessions"`
}

type SessionUseCase interface {
	GetSessionAndNextByID(id string) (*SessionDetails, error)
	GetTodaysSessions() ([]*models.Session, error)
}

type sessionRepository interface {
	GetByID(uuid.UUID) (*models.Session, error)
	GetNextSessions(uuid.UUID) ([]*models.Session, error)
	GetByDate(time.Time) ([]*models.Session, error)
}

type sessionUseCase struct {
	store sessionRepository
}

func NewSessionUseCase(store sessionRepository) SessionUseCase {
	return &sessionUseCase{store: store}
}

func (s *sessionUseCase) GetTodaysSessions() ([]*models.Session, error) {
	return s.store.GetByDate(time.Now())
}

func (s *sessionUseCase) GetSessionAndNextByID(id string) (*SessionDetails, error) {
	uuid, err := uuid.Parse(id)
	if err != nil {
		return nil, err
	}
	nextSessions, err := s.store.GetNextSessions(uuid)
	if err != nil {
		return nil, err
	}
	return &SessionDetails{NextSessions: nextSessions}, nil
}
