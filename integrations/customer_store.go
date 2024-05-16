package integrations

import (
	"database/sql"

	"github.com/google/uuid"
	"github.com/thalessathler/singular-monorepo/models"
)

type customerStore struct {
	db *sql.DB
}

type customerData struct {
	ID    uuid.UUID `db:"id"`
	Name  string    `db:"name"`
	Phone string    `db:"phone"`
}

func (c *customerStore) GetByID(id uuid.UUID) (*models.Customer, error) {
	tx, err := c.db.Begin()
	if err != nil {
		return nil, err
	}
	customer := &customerData{}
	err = tx.QueryRow("SELECT id, name, phone FROM customers WHERE id = ?", id).
		Scan(&customer.ID, &customer.Name, &customer.Phone)
	if err != nil {
		return nil, err
	}

	return &models.Customer{
		ID:    customer.ID,
		Name:  customer.Name,
		Phone: customer.Phone,
	}, nil
}

func (c *customerStore) Create(customer *models.Customer) error {
	tx, err := c.db.Begin()
	if err != nil {
		return err
	}
	_, err = tx.Exec("INSERT INTO customers (id, name, phone) VALUES (?, ?, ?)",
		customer.ID, customer.Name, customer.Phone)
	if err != nil {
		return err
	}
	return tx.Commit()
}

func (c *customerStore) GetAll() ([]*models.Customer, error) {
	tx, err := c.db.Begin()
	if err != nil {
		return nil, err
	}
	rows, err := tx.Query("SELECT id, name, phone FROM customers")
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	customers := []*models.Customer{}
	for rows.Next() {
		customer := &customerData{}
		err = rows.Scan(&customer.ID, &customer.Name, &customer.Phone)
		if err != nil {
			return nil, err
		}
		customers = append(customers, &models.Customer{
			ID:    customer.ID,
			Name:  customer.Name,
			Phone: customer.Phone,
		})
	}
	return customers, nil
}
