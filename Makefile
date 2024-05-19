.PHONY: build clean deploy
ARGS := $(wordlist 2,$(words $(MAKECMDGOALS)),$(MAKECMDGOALS))
DB_URL="test:test@tcp(localhost:3308)/singular?parseTime=true"

build:
	GOOS=linux GOARCH=amd64 CGO_ENABLED=0 go build -tags lambda.norpc -ldflags="-s -w" -o bin/api ./cmd/api/main.go

deploy: clean build
	sls deploy --verbose

migrate:
	./goose-migration mysql ${DB_URL} ${ARGS}

build-migrate:
	go build -o goose-migration migrations/*.go

db-up:
	docker compose up db -d
