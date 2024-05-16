package usecases

import (
	"github.com/google/uuid"
	"github.com/thalessathler/singular-monorepo/models"
)

type CustomerUseCase interface {
	CreateCustomer(name, phone string) error
	GetCustomerByID(id string) (*models.Customer, error)
	GetAllCustomers() ([]*models.Customer, error)
}

type customerRepository interface {
	Create(*models.Customer) error
	GetByID(uuid.UUID) (*models.Customer, error)
	GetAll() ([]*models.Customer, error)
}

type customerUseCase struct {
	store customerRepository
}

func NewCustomerUseCase(store customerRepository) CustomerUseCase {
	return &customerUseCase{store: store}
}

func (c *customerUseCase) CreateCustomer(name, phone string) error {
	customer := models.NewCustomer(name, phone)
	return c.store.Create(customer)
}

func (c *customerUseCase) GetCustomerByID(id string) (*models.Customer, error) {
	uuid, err := uuid.Parse(id)
	if err != nil {
		return nil, err
	}
	return c.store.GetByID(uuid)
}

func (c *customerUseCase) GetAllCustomers() ([]*models.Customer, error) {
	return c.store.GetAll()
}
