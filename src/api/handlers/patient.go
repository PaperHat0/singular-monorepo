package handlers

import (
	"net/http"

	"github.com/gin-gonic/gin"

	"github.com/thalessathler/singular-monorepo/src/usecases"
)

type PatientHandler struct {
	useCase usecases.PatientUseCase
}

type PatientDTO struct {
	Name  string `json:"name"`
	Phone string `json:"phone"`
	Email string `json:"email"`
}

func (p *PatientHandler) Create(c *gin.Context) {
	var patient PatientDTO
	if err := c.ShouldBindJSON(&patient); err != nil {
		c.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}
	if err := p.useCase.CreatePatient(c, patient.Name, patient.Email, patient.Phone); err != nil {
		c.JSON(http.StatusInternalServerError, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusCreated, patient)
}

// func (p *PatientHandler) GetAll(c *gin.Context) {
// 	psis, err := p.useCase.GetAll(c)
// 	if err != nil {
// 		c.JSON(http.StatusInternalServerError, gin.H{"error": err.Error()})
// 		return
// 	}
// 	c.JSON(http.StatusOK, psis)
// }

func SetupPatientHandler(r *gin.Engine, useCase usecases.PatientUseCase) {
	handler := &PatientHandler{useCase: useCase}
	r.POST("/patients", handler.Create)
}
