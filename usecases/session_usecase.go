package usecases

import (
	"github.com/google/uuid"
	"github.com/thalessathler/singular-monorepo/models"
)

const (
	OfficeOnline = "online"
	OfficeA      = "officeA"
	OfficeB      = "officeB"
)

type SessionUseCase interface{}

type sessionRepository interface {
	GetByID(uuid.UUID) (*models.Session, error)
}

type sessionUseCase struct {
	store sessionRepository
}

func NewSessionUseCase(store sessionRepository) SessionUseCase {
	return &sessionUseCase{store: store}
}
