package dynamodb

import (
	"context"

	"github.com/aws/aws-sdk-go/aws"
	"github.com/aws/aws-sdk-go/service/dynamodb"
	"github.com/aws/aws-sdk-go/service/dynamodb/dynamodbattribute"

	"github.com/thalessathler/singular-monorepo/src/entity"
)

const patientTableName = "patients"

type patientRepoDynamoDB struct {
	dynamodb *dynamodb.DynamoDB
}

func NewPatientRepoDynamoDB(dynamodb *dynamodb.DynamoDB) *patientRepoDynamoDB {
	return &patientRepoDynamoDB{dynamodb}
}

type PatientDTO struct {
	ID     string     `dynamodbav:"id"`
	Name   string     `dynamodbav:"name"`
	Phones []PhoneDTO `dynamodbav:"phones"`
	Email  string     `dynamodbav:"email"`
}

type PhoneDTO struct {
	Number string `dynamodbav:"number"`
	IsMain bool   `dynamodbav:"isMain"`
	Name   string `dynamodbav:"name"`
}

func (p *patientRepoDynamoDB) Create(ctx context.Context, patient *entity.Patient) error {
	patientDTO := PatientDTO{
		ID:     patient.ID,
		Name:   patient.Name,
		Email:  patient.Email,
		Phones: []PhoneDTO{},
	}

	for _, phone := range patient.Phones {
		patientDTO.Phones = append(patientDTO.Phones, PhoneDTO{
			Number: phone.Number,
			IsMain: phone.IsMain,
			Name:   phone.Name,
		})
	}

	av, err := dynamodbattribute.MarshalMap(patientDTO)
	if err != nil {
		return err
	}
	input := &dynamodb.PutItemInput{
		Item:      av,
		TableName: aws.String(patientTableName),
	}
	_, err = p.dynamodb.PutItem(input)
	if err != nil {
		return err
	}
	return nil
}

func (p *patientRepoDynamoDB) FindByID(ctx context.Context, id string) (*entity.Patient, error) {
	return nil, nil
}

// func (p *PatientRepoDinamoDB) FindAll(ctx context.Context) ([]*entity.Patient, error) {
// 	input := &dynamodb.ScanInput{
// 		TableName: aws.String(TableName),
// 	}
// 	result, err := p.dynamodb.Scan(input)
// 	if err != nil {
// 		return nil, err
// 	}
// 	psis := make([]*entity.Patient
// , 0)
// 	for _, item := range result.Items {
// 		psi := &Patient
// DTO{}
// 		err = dynamodbattribute.UnmarshalMap(item, psi)
// 		if err != nil {
// 			return nil, err
// 		}
// 		psis = append(psis, &entity.Patient
//   {
// 			ID:                 psi.ID,
// 			Name:               psi.Name,
// 			Phone:              psi.Phone,
// 			Email:              psi.Email,
// 			RegistrationNumber: psi.RegistrationNumber,
// 			PaymentNumber:      psi.PaymentNumber,
// 		})
// 	}
// 	return psis, nil
// }
