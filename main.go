package main

import (
	"log"

	"github.com/gin-gonic/gin"
	"github.com/thalessathler/singular-monorepo/api"
	"github.com/thalessathler/singular-monorepo/integrations"
	"github.com/thalessathler/singular-monorepo/usecases"
)

func main() {
	log.Default()
	r := gin.Default()

	log.Println("Starting Singular API")

	db := integrations.MySQLDB{}

	log.Println("initalizing database connection")
	err := db.Init("test", "test", "localhost:3308", "singular")
	if err != nil {
		panic(err)
	}
	defer db.Close()

	stores := db.StartStores()

	psychologistUseCase := usecases.NewPsychologistUseCase(stores.PsychologistStore)
	customerUseCase := usecases.NewCustomerUseCase(stores.CustomerStore)
	billingUseCase := usecases.NewBillingUseCase(stores.BillingStore, psychologistUseCase, customerUseCase)

	apis := []api.API{
		api.NewPsychologistAPI(psychologistUseCase),
		api.NewCustomerAPI(customerUseCase),
		api.NewBillingAPI(billingUseCase),
	}

	for _, api := range apis {
		api.RegisterRoutes(r)
	}

	err = r.Run(":8081")
	log.Println("API Running on port 8081")
	if err != nil {
		panic(err)
	}
}
