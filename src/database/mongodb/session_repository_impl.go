package mongodb

import (
	"context"
	"log"
	"time"

	"go.mongodb.org/mongo-driver/bson"
	"go.mongodb.org/mongo-driver/bson/primitive"
	"go.mongodb.org/mongo-driver/mongo"

	"github.com/thalessathler/singular-monorepo/src/domains/session"
)

const SessionRepositoryCollection = "Sessions"

type SessionRepositoryImpl struct {
	collection *mongo.Collection
}

type sessionMongo struct {
	ID        primitive.ObjectID `bson:"_id"`
	PatientID primitive.ObjectID `bson:"patient_id"`
	UserID    primitive.ObjectID `bson:"user_id"`
	Date      primitive.DateTime `bson:"date"`
	Price     float64            `bson:"price"`
	Notes     string             `bson:"notes"`
	CreatedAt primitive.DateTime `bson:"created_at"`
}

func sessionToDTO(s *session.Session) *sessionMongo {
	patientId, _ := primitive.ObjectIDFromHex(s.PatientID)
	userId, _ := primitive.ObjectIDFromHex(s.UserID)

	return &sessionMongo{
		PatientID: patientId,
		UserID:    userId,
		Date:      primitive.NewDateTimeFromTime(s.DateTime),
		Price:     s.Price,
		Notes:     s.Notes,
	}
}

func sessionFromDTO(s *sessionMongo) *session.Session {
	return &session.Session{
		PatientID: s.PatientID.Hex(),
		UserID:    s.UserID.Hex(),
		DateTime:  s.Date.Time(),
		Price:     s.Price,
		Notes:     s.Notes,
	}
}

func NewSessionRepositoryImpl(client *mongo.Client) *SessionRepositoryImpl {
	return &SessionRepositoryImpl{
		collection: client.Database(DatabaseName).
			Collection(SessionRepositoryCollection, bsonOpts),
	}
}

func (s *SessionRepositoryImpl) Create(ctx context.Context, session *session.Session) error {
	createdSession := sessionToDTO(session)
	createdSession.ID = primitive.NewObjectID()
	createdSession.CreatedAt = primitive.NewDateTimeFromTime(time.Now())
	_, err := s.collection.InsertOne(ctx, createdSession)
	return err
}

func (s *SessionRepositoryImpl) FindByPatientID(
	ctx context.Context,
	id string,
) ([]*session.Session, error) {
	var sessions []*session.Session
	patientID, _ := primitive.ObjectIDFromHex(id)
	cursor, err := s.collection.Find(ctx, bson.M{"patient_id": patientID})
	if err != nil {
		return nil, err
	}
	defer cursor.Close(ctx)
	for cursor.Next(ctx) {
		var session sessionMongo
		err := cursor.Decode(&session)
		if err != nil {
			return nil, err
		}
		sessions = append(sessions, sessionFromDTO(&session))
	}
	return sessions, nil
}

func (s *SessionRepositoryImpl) FindByUserID(
	ctx context.Context,
	id string,
) ([]*session.Session, error) {
	var sessions []*session.Session
	userID, _ := primitive.ObjectIDFromHex(id)
	cursor, err := s.collection.Find(ctx, bson.M{"user_id": userID})
	log.Println("cursor: ", cursor)
	if err != nil {
		return nil, err
	}
	defer cursor.Close(ctx)
	for cursor.Next(ctx) {
		var session sessionMongo
		err := cursor.Decode(&session)
		if err != nil {
			return nil, err
		}
		sessions = append(sessions, sessionFromDTO(&session))
	}
	log.Println("sessions: ", sessions)
	return sessions, nil
}
