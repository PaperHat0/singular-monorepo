package api

import (
	"net/http"

	"github.com/gin-gonic/gin"
	"github.com/thalessathler/singular-monorepo/usecases"
)

type PsychologistAPI struct {
	usecase usecases.PsychologistUseCase
}

func NewPsychologistAPI(usecase usecases.PsychologistUseCase) *PsychologistAPI {
	return &PsychologistAPI{usecase}
}

func (p *PsychologistAPI) GetByID(c *gin.Context) {
	id := c.Param("id")
	if id == "" {
		c.JSON(http.StatusBadRequest, gin.H{"error": "ID is required"})
	}
	psychologist, err := p.usecase.GetPsychologistByID(id)
	if err != nil {
		c.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusOK, gin.H{"data": psychologist})
}

func (p *PsychologistAPI) Create(c *gin.Context) {
	psychologistDTO := struct {
		Name       string `json:"name"`
		Phone      string `json:"phone"`
		PaymentKey string `json:"payment_key"`
	}{}
	if err := c.ShouldBindJSON(&psychologistDTO); err != nil {
		c.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}

	err := p.usecase.CreatePsychologist(psychologistDTO.Name, psychologistDTO.Phone, psychologistDTO.PaymentKey)
	if err != nil {
		c.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}

	c.JSON(http.StatusCreated, gin.H{"message": "Psychologist created successfully"})
}

func (p *PsychologistAPI) GetAll(c *gin.Context) {
	psychologists, err := p.usecase.GetAllPsychologists()
	if err != nil {
		c.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusOK, gin.H{"data": psychologists})
}

func (p *PsychologistAPI) RegisterRoutes(r *gin.Engine) {
	r.GET("/psychologists/:id", p.GetByID)
	r.GET("/psychologists", p.GetAll)
	r.POST("/psychologists", p.Create)
}
