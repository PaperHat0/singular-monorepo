package usecases

import (
	"context"

	"github.com/thalessathler/singular-monorepo/src/entity"
)

type PatientService struct {
	repo PatientRepository
}

func NewPatientService(repo PatientRepository) *PatientService {
	return &PatientService{repo}
}

func (p *PatientService) CreatePatient(ctx context.Context, name, email, phone string) error {
	return p.repo.Create(ctx, entity.NewPatient(name, phone, email))
}

func (p *PatientService) FindByID(ctx context.Context, id string) (*entity.Patient, error) {
	return p.repo.FindByID(ctx, id)
}
