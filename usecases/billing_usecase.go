package usecases

import (
	"time"

	"github.com/thalessathler/singular-monorepo/models"
)

type BillingUseCase interface {
	CreateBilling(sessionsAmount int, totalprice float64,
		startDate, psychologist, customer string, office string) error
	GetAllBillings(active bool) ([]models.Billing, error)
	GetMonthlyBillings(month string) ([]*MonthlyBilling, error)
}

type billingRepository interface {
	Create(*models.Billing) error
	GetAll(bool) ([]models.Billing, error)
	GetBillsByMonth(string) ([]*models.Billing, error)
}

type billingUseCaseImpl struct {
	store billingRepository
	psy   PsychologistUseCase
	cus   CustomerUseCase
}

type MonthlyBilling struct {
	Psychologist *models.Psychologist
	TotalPayment float64
	Billings     []*models.Billing
}

func NewBillingUseCase(store billingRepository, psy PsychologistUseCase, cus CustomerUseCase) BillingUseCase {
	return &billingUseCaseImpl{store, psy, cus}
}

func (b *billingUseCaseImpl) CreateBilling(sessionsAmount int, totalprice float64,
	startDate, psychologistID, customerID string, office string,
) error {
	psychologist, err := b.psy.GetPsychologistByID(psychologistID)
	if err != nil {
		return err
	}
	customer, err := b.cus.GetCustomerByID(customerID)
	if err != nil {
		return err
	}

	date, err := time.Parse(time.RFC3339, startDate)
	if err != nil {
		return err
	}

	billing := models.NewBilling(sessionsAmount, totalprice, date, psychologist, customer, office)
	return b.store.Create(billing)
}

func (b *billingUseCaseImpl) GetAllBillings(active bool) ([]models.Billing, error) {
	return b.store.GetAll(active)
}

func (b *billingUseCaseImpl) GetMonthlyBillings(month string) ([]*MonthlyBilling, error) {
	billings, err := b.store.GetBillsByMonth(month)
	if err != nil {
		return nil, err
	}
	monthlyBillings := make([]*MonthlyBilling, 0)
	for _, bill := range billings {
		if len(monthlyBillings) == 0 {
			monthlyBillings = append(monthlyBillings, &MonthlyBilling{
				Psychologist: bill.GetPsychologist(),
				Billings:     []*models.Billing{bill},
				TotalPayment: bill.TotalPrice,
			})
			continue
		}
		for _, monthlyBill := range monthlyBillings {
			if monthlyBill.Psychologist.ID == bill.GetPsychologist().ID {
				monthlyBill.Billings = append(monthlyBill.Billings, bill)
				monthlyBill.TotalPayment = monthlyBill.TotalPayment + bill.TotalPrice
				break
			}
			monthlyBillings = append(monthlyBillings, &MonthlyBilling{
				Psychologist: bill.GetPsychologist(),
				Billings:     []*models.Billing{bill},
				TotalPayment: bill.TotalPrice,
			})
		}
	}
	return monthlyBillings, nil
}
