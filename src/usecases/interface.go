package usecases

import (
	"context"

	"github.com/thalessathler/singular-monorepo/src/entity"
)

type BillingRepository interface {
	Create(ctx context.Context, billing *entity.Billing) error
}

type BillingUseCase interface {
	CreateBilling(
		ctx context.Context,
		psiEmail, patientName, patientNumber, paymentDate, firstSessionDate, createdBy string,
		sessionsNumber int,
		price float64,
	) error
}

type PatientRepository interface {
	Create(ctx context.Context, patient *entity.Patient) error
	FindByID(ctx context.Context, id string) (*entity.Patient, error)
}

type PatientUseCase interface {
	CreatePatient(ctx context.Context, name, email, phone string) error
}

type PsiRepository interface {
	Create(ctx context.Context, psi *entity.Psi) error
	FindAll(ctx context.Context) ([]*entity.Psi, error)
	FindByEmail(ctx context.Context, email string) (*entity.Psi, error)
}

type PsiUseCase interface {
	CreatePsi(
		ctx context.Context,
		name, phone, registrationNumber, email, paymentNumber string,
	) error
	GetAll(ctx context.Context) ([]*entity.Psi, error)
	GetPsiByEmail(ctx context.Context, email string) (*entity.Psi, error)
}
