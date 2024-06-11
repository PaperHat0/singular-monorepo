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
	sessionUseCase := usecases.NewSessionUseCase(stores.SessionStore)

	apis := []api.API{
		api.NewPsychologistAPI(psychologistUseCase),
		api.NewCustomerAPI(customerUseCase),
		api.NewBillingAPI(billingUseCase),
		api.NewSessionAPI(sessionUseCase),
	}

	cors := func() gin.HandlerFunc {
		return func(c *gin.Context) {
			c.Writer.Header().Set("Access-Control-Allow-Origin", "*")
			c.Writer.Header().Set("Access-Control-Allow-Credentials", "true")
			c.Writer.Header().Set("Access-Control-Allow-Headers", "Content-Type")
			c.Writer.Header().Set("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS")

			if c.Request.Method == "OPTIONS" {
				c.AbortWithStatus(204)
				return
			}
		}
	}

	r.Use(cors())

	for _, api := range apis {
		api.RegisterRoutes(r)
	}

	err = r.Run(":8081")
	log.Println("API Running on port 8081")
	if err != nil {
		panic(err)
	}
}
