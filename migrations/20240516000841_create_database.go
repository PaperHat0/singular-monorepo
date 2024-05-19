package main

import (
	"context"
	"database/sql"

	"github.com/pressly/goose/v3"
)

func init() {
	goose.AddMigrationContext(upCreateDatabase, downCreateDatabase)
}

func upCreateDatabase(ctx context.Context, tx *sql.Tx) error {
	_, err := tx.ExecContext(ctx, "CREATE DATABASE IF NOT EXISTS singular")
	return err
}

func downCreateDatabase(ctx context.Context, tx *sql.Tx) error {
	_, err := tx.ExecContext(ctx, "DROP DATABASE singular")
	return err
}
