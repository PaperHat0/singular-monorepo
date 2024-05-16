package main

import (
	"context"
	"database/sql"

	"github.com/pressly/goose/v3"
)

func init() {
	goose.AddMigrationContext(upAddBillingsTable, downAddBillingsTable)
}

func upAddBillingsTable(ctx context.Context, tx *sql.Tx) error {
	_, err := tx.ExecContext(ctx, `CREATE TABLE singular.billings (
    id VARCHAR(255) PRIMARY KEY,
    total_price DECIMAL(10,2) NOT NULL,
    payment_date DATETIME NOT NULL
  )`)
	return err
}

func downAddBillingsTable(ctx context.Context, tx *sql.Tx) error {
	_, err := tx.ExecContext(ctx, "DROP TABLE billings")
	return err
}
