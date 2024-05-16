package main

import (
	"context"
	"database/sql"

	"github.com/pressly/goose/v3"
)

func init() {
	goose.AddMigrationContext(upAddSessionTable, downAddSessionTable)
}

func upAddSessionTable(ctx context.Context, tx *sql.Tx) error {
	_, err := tx.ExecContext(ctx, `CREATE TABLE singular.sessions (
    id VARCHAR(255) PRIMARY KEY,
    psychologist_id VARCHAR(255) NOT NULL,
    customer_id VARCHAR(255) NOT NULL,
    billing_id VARCHAR(255) NOT NULL,
    date DATETIME NOT NULL,
    office VARCHAR(255) NOT NULL,
    status VARCHAR(255) NOT NULL,
  FOREIGN KEY (psychologist_id) REFERENCES psychologists(id),
  FOREIGN KEY (customer_id) REFERENCES customers(id)
  )`)
	return err
}

func downAddSessionTable(ctx context.Context, tx *sql.Tx) error {
	_, err := tx.ExecContext(ctx, "DROP TABLE sessions")
	return err
}
