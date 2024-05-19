package usecases

import (
	"github.com/google/uuid"
	"github.com/thalessathler/singular-monorepo/models"
)

type PsychologistUseCase interface {
	CreatePsychologist(name, phone, paymentKey string) error
	GetPsychologistByID(id string) (*models.Psychologist, error)
	GetAllPsychologists() ([]*models.Psychologist, error)
}

type psychologistRepository interface {
	Create(*models.Psychologist) error
	GetByID(id uuid.UUID) (*models.Psychologist, error)
	GetAll() ([]*models.Psychologist, error)
}

type psychologistUseCase struct {
	store psychologistRepository
}

func NewPsychologistUseCase(store psychologistRepository) PsychologistUseCase {
	return &psychologistUseCase{store: store}
}

func (p *psychologistUseCase) CreatePsychologist(name, phone, paymentKey string) error {
	psychologist := models.NewPsychologist(name, phone, paymentKey)
	return p.store.Create(psychologist)
}

func (p *psychologistUseCase) GetPsychologistByID(id string) (*models.Psychologist, error) {
	uuid, err := uuid.Parse(id)
	if err != nil {
		return nil, err
	}
	return p.store.GetByID(uuid)
}

func (p *psychologistUseCase) GetAllPsychologists() ([]*models.Psychologist, error) {
	return p.store.GetAll()
}
