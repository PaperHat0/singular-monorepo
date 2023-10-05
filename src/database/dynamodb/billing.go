package dynamodb

import (
	"context"
	"time"

	"github.com/aws/aws-sdk-go/aws"
	"github.com/aws/aws-sdk-go/service/dynamodb"
	"github.com/aws/aws-sdk-go/service/dynamodb/dynamodbattribute"

	"github.com/thalessathler/singular-monorepo/src/entity"
)

const billingTableName = "billings"

type billingRepoDinamoDB struct {
	dynamodb *dynamodb.DynamoDB
}

func NewBillingRepoDynamoDB(dynamodb *dynamodb.DynamoDB) *billingRepoDinamoDB {
	return &billingRepoDinamoDB{dynamodb}
}

type BillingDTO struct {
	ID                string        `dynamodbav:"id"`
	Patient           PatientDTO    `dynamodbav:"patient"`
	PsychologistEmail string        `dynamodbav:"psychologist_email"`
	Price             float64       `dynamodbav:"price"`
	PaymentDate       string        `dynamodbav:"payment_date"`
	Sessions          []SessionsDTO `dynamodbav:"sessions"`
	CreatedAt         string        `dynamodbav:"created_at"`
	UpdatedAt         string        `dynamodbav:"updated_at"`
	CreatedBy         string        `dynamodbav:"created_by"`
}

type SessionsDTO struct {
	ID     string `dynamodbav:"id"`
	Date   string `dynamodbav:"date"`
	Done   bool   `dynamodbav:"done"`
	Office int    `dynamodbav:"office"`
}

func (p *billingRepoDinamoDB) Create(ctx context.Context, billing *entity.Billing) error {
	billingDTO := BillingDTO{
		ID:                billing.ID,
		PsychologistEmail: billing.PsychologistEmail,
		Patient: PatientDTO{
			Name: billing.Patient.Name,
		},
		PaymentDate: billing.PaymentDate,
		Price:       billing.Price,
		Sessions:    []SessionsDTO{},
		CreatedBy:   billing.CreatedBy,
		CreatedAt:   time.Now().Format("02/01/2006 15:04"),
		UpdatedAt:   time.Now().Format("02/01/2006 15:04"),
	}

	for _, s := range billing.Sessions {
		billingDTO.Sessions = append(billingDTO.Sessions, SessionsDTO{
			ID:     s.ID,
			Date:   s.Date,
			Done:   s.Done,
			Office: s.Office,
		})
	}

	for _, p := range billing.Patient.Phones {
		billingDTO.Patient.Phones = append(billingDTO.Patient.Phones, PhoneDTO{
			Number: p.Number,
			IsMain: p.IsMain,
			Name:   p.Name,
		})
	}

	av, err := dynamodbattribute.MarshalMap(billingDTO)
	if err != nil {
		return err
	}
	input := &dynamodb.PutItemInput{
		Item:      av,
		TableName: aws.String(billingTableName),
	}
	_, err = p.dynamodb.PutItem(input)
	if err != nil {
		return err
	}
	return nil
}
