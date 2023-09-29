package dynamodb

import (
	"context"

	"github.com/aws/aws-sdk-go/aws"
	"github.com/aws/aws-sdk-go/service/dynamodb"
	"github.com/aws/aws-sdk-go/service/dynamodb/dynamodbattribute"

	"github.com/thalessathler/singular-monorepo/src/entity"
)

const psiTableName = "psychologists"

type psiRepoDinamoDB struct {
	dynamodb *dynamodb.DynamoDB
}

func NewPsiRepoDinamoDB(dynamodb *dynamodb.DynamoDB) *psiRepoDinamoDB {
	return &psiRepoDinamoDB{dynamodb}
}

type PsiDTO struct {
	ID                 string `dynamodbav:"id"`
	Name               string `dynamodbav:"name"`
	Phone              string `dynamodbav:"phones"`
	Email              string `dynamodbav:"email"`
	RegistrationNumber string `dynamodbav:"registrationNumber"`
	PaymentNumber      string `dynamodbav:"paymentNumber"`
}

func (p *psiRepoDinamoDB) Create(ctx context.Context, psi *entity.Psi) error {
	psiDTO := PsiDTO{
		ID:                 psi.ID,
		Name:               psi.Name,
		Phone:              psi.Phone,
		Email:              psi.Email,
		RegistrationNumber: psi.RegistrationNumber,
		PaymentNumber:      psi.PaymentNumber,
	}
	av, err := dynamodbattribute.MarshalMap(psiDTO)
	if err != nil {
		return err
	}
	input := &dynamodb.PutItemInput{
		Item:      av,
		TableName: aws.String(psiTableName),
	}
	_, err = p.dynamodb.PutItem(input)
	if err != nil {
		return err
	}
	return nil
}

func (p *psiRepoDinamoDB) FindAll(ctx context.Context) ([]*entity.Psi, error) {
	input := &dynamodb.ScanInput{
		TableName: aws.String(psiTableName),
	}
	result, err := p.dynamodb.Scan(input)
	if err != nil {
		return nil, err
	}
	psis := make([]*entity.Psi, 0)
	for _, item := range result.Items {
		psi := &PsiDTO{}
		err = dynamodbattribute.UnmarshalMap(item, psi)
		if err != nil {
			return nil, err
		}
		psis = append(psis, &entity.Psi{
			ID:                 psi.ID,
			Name:               psi.Name,
			Phone:              psi.Phone,
			Email:              psi.Email,
			RegistrationNumber: psi.RegistrationNumber,
			PaymentNumber:      psi.PaymentNumber,
		})
	}
	return psis, nil
}

func (p *psiRepoDinamoDB) FindByEmail(ctx context.Context, email string) (*entity.Psi, error) {
	input := &dynamodb.QueryInput{
		TableName:              aws.String(psiTableName),
		IndexName:              aws.String("email-index"),
		KeyConditionExpression: aws.String("email = :email"),
		ExpressionAttributeValues: map[string]*dynamodb.AttributeValue{
			":email": {
				S: aws.String(email), // Replace with the email you want to query
			},
		},
	}
	result, err := p.dynamodb.Query(input)
	if err != nil {
		return nil, err
	}

	psi := &PsiDTO{}
	err = dynamodbattribute.UnmarshalMap(result.Items[0], psi)
	if err != nil {
		return nil, err
	}

	return &entity.Psi{
		ID:                 psi.ID,
		Name:               psi.Name,
		Phone:              psi.Phone,
		Email:              psi.Email,
		RegistrationNumber: psi.RegistrationNumber,
		PaymentNumber:      psi.PaymentNumber,
	}, nil
}
