package mongodb

import (
	"context"
	"time"

	"go.mongodb.org/mongo-driver/bson"
	"go.mongodb.org/mongo-driver/bson/primitive"
	"go.mongodb.org/mongo-driver/mongo"

	"github.com/thalessathler/singular-monorepo/src/domains/patient"
)

const PatientMongoCollection = "Patients"

type patientMongo struct {
	ID        primitive.ObjectID `bson:"_id"`
	Name      string             `bson:"name"`
	Phone     string             `bson:"phone"`
	CreatedAt primitive.DateTime `bson:"created_at"`
}

func patientToDTO(p *patient.Patient) *patientMongo {
	return &patientMongo{
		Name:  p.Name,
		Phone: p.Phone,
	}
}

func patientFromDTO(p *patientMongo) *patient.Patient {
	return &patient.Patient{
		ID:    p.ID.Hex(),
		Name:  p.Name,
		Phone: p.Phone,
	}
}

type PatientRepositoryImpl struct {
	collection *mongo.Collection
}

func NewPatientRepositoryImpl(client *mongo.Client) *PatientRepositoryImpl {
	return &PatientRepositoryImpl{
		collection: client.Database(DatabaseName).
			Collection(PatientMongoCollection, bsonOpts),
	}
}

func (p *PatientRepositoryImpl) Create(ctx context.Context, patient *patient.Patient) error {
	createdPatient := patientToDTO(patient)
	createdPatient.ID = primitive.NewObjectID()
	createdPatient.CreatedAt = primitive.NewDateTimeFromTime(time.Now())
	_, err := p.collection.InsertOne(ctx, createdPatient)
	return err
}

func (p *PatientRepositoryImpl) FindByID(ctx context.Context, id string) (*patient.Patient, error) {
	var patient patientMongo
	patientID, _ := primitive.ObjectIDFromHex(id)
	err := p.collection.FindOne(ctx, bson.M{"_id": patientID}).Decode(&patient)
	return patientFromDTO(&patient), err
}
