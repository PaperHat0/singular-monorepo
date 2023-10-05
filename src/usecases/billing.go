package usecases

import (
	"context"

	"github.com/thalessathler/singular-monorepo/src/entity"
)

type BillingService struct {
	repo BillingRepository
}

func NewBillingService(repo BillingRepository) *BillingService {
	return &BillingService{repo}
}

func (b *BillingService) CreateBilling(
	ctx context.Context,
	psiEmail, patientName, patientNumber, paymentDate, firstSessionDate string,
	sessionsNumber int,
	price float64,
) error {
	billing := entity.NewBilling(
		psiEmail,
		patientName,
		patientNumber,
		paymentDate,
		firstSessionDate,
		sessionsNumber,
		price,
	)
	return b.repo.Create(ctx, billing)
}
