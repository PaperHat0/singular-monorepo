package api

import (
	"net/http"

	"github.com/gin-gonic/gin"
	"github.com/thalessathler/singular-monorepo/usecases"
)

type SessionAPI struct {
	usecase usecases.SessionUseCase
}

func NewSessionAPI(usecase usecases.SessionUseCase) *SessionAPI {
	return &SessionAPI{usecase}
}

func (s *SessionAPI) GetTodaysSessions(c *gin.Context) {
	sessions, err := s.usecase.GetTodaysSessions()
	if err != nil {
		c.JSON(http.StatusInternalServerError, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusOK, sessions)
}

func (s *SessionAPI) GetNextSessionsByID(c *gin.Context) {
	id := c.Param("id")
	if id == "" {
		c.JSON(http.StatusBadRequest, gin.H{"error": "ID is required"})
	}
	sessionDetails, err := s.usecase.GetSessionAndNextByID(id)
	if err != nil {
		c.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusOK, sessionDetails)
}

func (s *SessionAPI) RegisterRoutes(r *gin.Engine) {
	r.GET("/sessions/today", s.GetTodaysSessions)
	r.GET("/sessions/:id/next", s.GetNextSessionsByID)
}
