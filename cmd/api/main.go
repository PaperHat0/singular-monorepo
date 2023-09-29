package main

import (
	"context"
	"log"

	"github.com/aws/aws-lambda-go/events"
	"github.com/aws/aws-lambda-go/lambda"
	ginadapter "github.com/awslabs/aws-lambda-go-api-proxy/gin"
	"github.com/gin-gonic/gin"

	"github.com/thalessathler/singular-monorepo/src/api/handlers"
	"github.com/thalessathler/singular-monorepo/src/api/middlewares"
	"github.com/thalessathler/singular-monorepo/src/database/dynamodb"
	"github.com/thalessathler/singular-monorepo/src/usecases/patient"
	"github.com/thalessathler/singular-monorepo/src/usecases/psi"
)

var ginLambda *ginadapter.GinLambda

func init() {
	// stdout and stderr are sent to AWS CloudWatch Logs
	log.Printf("Gin cold start")
	r := gin.Default()
	r.GET("/ping", func(c *gin.Context) {
		c.JSON(200, gin.H{
			"message": "pong",
		})
	})

	dynamoDB := dynamodb.InitDB()

	psiRepo := dynamodb.NewPsiRepoDinamoDB(dynamoDB)

	psiService := psi.NewPsiService(psiRepo)

	patientsRepo := dynamodb.NewPatientRepoDynamoDB(dynamoDB)

	patientService := patient.NewPatientService(patientsRepo)

	r.Use(middlewares.CORSMiddleware())

	handlers.SetupPsiHandler(r, psiService)
	handlers.SetupPatientHandler(r, patientService)

	ginLambda = ginadapter.New(r)
}

func Handler(
	ctx context.Context,
	req events.APIGatewayProxyRequest,
) (events.APIGatewayProxyResponse, error) {
	// If no name is provided in the HTTP request body, throw an error
	return ginLambda.ProxyWithContext(ctx, req)
}

func main() {
	lambda.Start(Handler)
}
