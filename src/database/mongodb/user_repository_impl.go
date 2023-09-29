package mongodb

import (
	"context"
	"log"
	"time"

	"go.mongodb.org/mongo-driver/bson"
	"go.mongodb.org/mongo-driver/bson/primitive"
	"go.mongodb.org/mongo-driver/mongo"

	"github.com/thalessathler/singular-monorepo/src/domains/user"
)

const UserMongoCollection = "Users"

type userModel struct {
	ID        primitive.ObjectID `bson:"_id"`
	Name      string             `bson:"name"`
	Phone     string             `bson:"phone"`
	CreatedAt primitive.DateTime `bson:"created_at"`
}

func (um *userModel) toDTO(u *user.User) {
	um.Name = u.Name
	um.Phone = u.Phone
}

func (u *userModel) fromDTO() *user.User {
	return &user.User{
		ID:    u.ID.Hex(),
		Name:  u.Name,
		Phone: u.Phone,
	}
}

type UserRepositoryImpl struct {
	collection *mongo.Collection
}

func NewUserRepositoryImpl(client *mongo.Client) *UserRepositoryImpl {
	return &UserRepositoryImpl{
		collection: client.Database(DatabaseName).Collection(UserMongoCollection),
	}
}

func (u *UserRepositoryImpl) Create(ctx context.Context, user *user.User) error {
	var createdUser userModel
	createdUser.toDTO(user)
	createdUser.ID = primitive.NewObjectID()
	createdUser.CreatedAt = primitive.NewDateTimeFromTime(time.Now())

	log.Println("creating user", createdUser)
	_, err := u.collection.InsertOne(ctx, createdUser)
	return err
}

func (u *UserRepositoryImpl) FindByID(ctx context.Context, id string) (*user.User, error) {
	var user userModel
	userID, _ := primitive.ObjectIDFromHex(id)
	err := u.collection.FindOne(ctx, bson.M{"_id": userID}).Decode(&user)
	return user.fromDTO(), err
}

func (u *UserRepositoryImpl) FindAll(ctx context.Context) ([]*user.User, error) {
	var users []*user.User
	cursor, err := u.collection.Find(ctx, bson.D{{}})
	if err != nil {
		return nil, err
	}
	defer cursor.Close(ctx)
	for cursor.Next(ctx) {
		var user userModel
		err := cursor.Decode(&user)
		if err != nil {
			return nil, err
		}
		users = append(users, user.fromDTO())
	}
	return users, nil
}
