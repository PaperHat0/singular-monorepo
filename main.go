package main

import (
	"github.com/gin-gonic/gin"

	"github.com/thalessathler/singular-monorepo/src/api/handlers"
	"github.com/thalessathler/singular-monorepo/src/api/middlewares"
	"github.com/thalessathler/singular-monorepo/src/database/dynamodb"
	"github.com/thalessathler/singular-monorepo/src/usecases"
	"github.com/thalessathler/singular-monorepo/src/utils"
)

func main() {
	config := utils.NewConfig()

	dynamoDB := dynamodb.InitDB()

	psiRepo := dynamodb.NewPsiRepoDinamoDB(dynamoDB)

	psiService := usecases.NewPsiService(psiRepo)

	patientRepo := dynamodb.NewPatientRepoDynamoDB(dynamoDB)

	patientService := usecases.NewPatientService(patientRepo)

	billingRepo := dynamodb.NewBillingRepoDynamoDB(dynamoDB)

	billingSvc := usecases.NewBillingService(billingRepo)

	router := gin.Default()
	router.Use(middlewares.CORSMiddleware())

	handlers.SetupPsiHandler(router, psiService)
	handlers.SetupPatientHandler(router, patientService)
	handlers.SetupBillingHandler(router, billingSvc)
	router.Run(config.Port)
}
