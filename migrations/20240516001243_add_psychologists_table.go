package main

import (
	"context"
	"database/sql"

	"github.com/pressly/goose/v3"
)

func init() {
	goose.AddMigrationContext(upAddPsychologistsTable, downAddPsychologistsTable)
}

func upAddPsychologistsTable(ctx context.Context, tx *sql.Tx) error {
	_, err := tx.ExecContext(ctx, `CREATE TABLE singular.psychologists (
		id VARCHAR(255) PRIMARY KEY,
		name VARCHAR(255) NOT NULL,
		phone VARCHAR(255) UNIQUE NOT NULL,
		payment_key VARCHAR(255) NOT NULL
	)`)
	return err
}

func downAddPsychologistsTable(ctx context.Context, tx *sql.Tx) error {
	_, err := tx.ExecContext(ctx, "DROP TABLE psychologists")
	return err
}
