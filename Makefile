.PHONY: build clean deploy

build:
	GOOS=linux GOARCH=amd64 CGO_ENABLED=0 go build -tags lambda.norpc -ldflags="-s -w" -o bin/api ./cmd/api/main.go

deploy: clean build
	sls deploy --verbose
