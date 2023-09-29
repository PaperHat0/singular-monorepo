package usecases

import (
	"context"

	"github.com/thalessathler/singular-monorepo/src/entity"
)

type PsiService struct {
	repo PsiRepository
}

func NewPsiService(repo PsiRepository) *PsiService {
	return &PsiService{repo}
}

func (p *PsiService) CreatePsi(
	ctx context.Context,
	name, phone, registrationNumber, email, paymentNumber string,
) error {
	psi, err := entity.NewPsi(name, phone, registrationNumber, email, paymentNumber)
	if err != nil {
		return err
	}

	return p.repo.Create(ctx, psi)
}

func (p *PsiService) GetAll(ctx context.Context) ([]*entity.Psi, error) {
	return p.repo.FindAll(ctx)
}

func (p *PsiService) GetPsiByEmail(ctx context.Context, email string) (*entity.Psi, error) {
	return p.repo.FindByEmail(ctx, email)
}
