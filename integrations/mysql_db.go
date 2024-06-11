package integrations

import (
	"database/sql"
	"fmt"

	_ "github.com/go-sql-driver/mysql"
)

type MySQLDB struct {
	DB *sql.DB
}

func (m *MySQLDB) Init(user, password, host, dbname string) error {
	dsn := fmt.Sprintf("%s:%s@tcp(%s)/%s?charset=utf8mb4&parseTime=True&loc=Local", user, password, host, dbname)
	db, err := sql.Open("mysql", dsn)
	db.SetMaxIdleConns(5)
	if err != nil {
		return err
	}

	if err := db.Ping(); err != nil {
		db.Close()
		return err
	}

	m.DB = db

	return nil
}

func (m *MySQLDB) Close() error {
	return m.DB.Close()
}

func (m *MySQLDB) StartStores() *DataStorage {
	psyStore := &psychologistStore{db: m.DB}
	cusStore := &customerStore{db: m.DB}
	sessionStore := NewSessionStore(m.DB, psyStore, cusStore)
	billingStore := NewBillingStore(m.DB, sessionStore)
	return &DataStorage{
		PsychologistStore: psyStore,
		CustomerStore:     cusStore,
		SessionStore:      sessionStore,
		BillingStore:      billingStore,
	}
}
