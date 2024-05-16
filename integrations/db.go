package integrations

type DataStorage struct {
	PsychologistStore *psychologistStore
	CustomerStore     *customerStore
	SessionStore      *sessionStore
	BillingStore      *billingStore
}

type DB interface {
	Close() error
	StartStores() *DataStorage
	Init() error
}
