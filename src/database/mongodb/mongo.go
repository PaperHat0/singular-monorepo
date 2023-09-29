package mongodb

import (
	"context"
	"time"

	"go.mongodb.org/mongo-driver/mongo"
	"go.mongodb.org/mongo-driver/mongo/options"
	"go.mongodb.org/mongo-driver/mongo/readpref"
)

var bsonOpts = &options.CollectionOptions{
	BSONOptions: &options.BSONOptions{
		UseJSONStructTags: false,
	},
}

const DatabaseName = "SingularMonorepo"

func InitDB(DBURL string) (*mongo.Client, error) {
	ctx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
	defer cancel()
	client, err := mongo.Connect(
		ctx,
		options.Client().ApplyURI(DBURL),
	)
	if err != nil {
		return nil, err
	}

	return client, nil
}

func PingDB(client *mongo.Client) error {
	ctx, cancel := context.WithTimeout(context.Background(), 2*time.Second)
	defer cancel()
	err := client.Ping(ctx, readpref.Primary())
	return err
}
