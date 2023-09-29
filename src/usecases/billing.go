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

func (b *BillingService) Create(ctx context.Context, billing *entity.Billing) error {
	return b.repo.Create(ctx, billing)
}

func (b *BillingService) FindByUserID(ctx context.Context, id string) (*entity.Billing, error) {
	return b.repo.FindByUserID(ctx, id)
}

func (b *BillingService) AddSession(
	ctx context.Context,
	id string,
	session *entity.Session,
) error {
	return b.repo.AddSession(ctx, id, session)
}
