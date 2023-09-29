package main

import (
	"github.com/gin-gonic/gin"

	"github.com/thalessathler/singular-monorepo/src/api/handlers"
	"github.com/thalessathler/singular-monorepo/src/api/middlewares"
	"github.com/thalessathler/singular-monorepo/src/database/dynamodb"
	"github.com/thalessathler/singular-monorepo/src/usecases/patient"
	"github.com/thalessathler/singular-monorepo/src/usecases/psi"
	"github.com/thalessathler/singular-monorepo/src/utils"
)

func main() {
	config := utils.NewConfig()

	dynamoDB := dynamodb.InitDB()

	psiRepo := dynamodb.NewPsiRepoDinamoDB(dynamoDB)

	psiService := psi.NewPsiService(psiRepo)

	patientRepo := dynamodb.NewPatientRepoDynamoDB(dynamoDB)

	patientService := patient.NewPatientService(patientRepo)

	router := gin.Default()
	router.Use(middlewares.CORSMiddleware())

	handlers.SetupPsiHandler(router, psiService)
	handlers.SetupPatientHandler(router, patientService)
	router.Run(config.Port)
}
