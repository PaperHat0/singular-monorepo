package utils

import "os"

type Config struct {
	DatabaseURL string `env:"DATABASE_URL"`
	Port        string `env:"PORT"`
	Env         string `env:"ENV"`
}

func NewConfig() *Config {
	return &Config{
		DatabaseURL: getEnv("DATABASE_URL", "mongodb://root:example@localhost:27017/"),
		Port:        getEnv("PORT", ":2121"),
		Env:         getEnv("ENV", "dev"),
	}
}

func getEnv(key, fallback string) string {
	if value, ok := os.LookupEnv(key); ok {
		return value
	}
	return fallback
}
