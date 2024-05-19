package api

import "github.com/gin-gonic/gin"

type API interface {
	RegisterRoutes(r *gin.Engine)
}
