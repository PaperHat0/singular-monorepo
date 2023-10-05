package handlers

import (
	"net/http"

	"github.com/gin-gonic/gin"

	"github.com/thalessathler/singular-monorepo/src/usecases"
)

type BillingHandler struct {
	useCase usecases.BillingUseCase
}

type BillingDTO struct {
	PsychologistEmail string  `json:"psychologist_email"`
	PatientName       string  `json:"patient_name"`
	PatientPhone      string  `json:"patient_phone"`
	SessionsNumber    int     `json:"sessions_number"`
	Price             float64 `json:"price"`
	PaymentDate       string  `json:"payment_date"`
	FirstSessionDate  string  `json:"first_session_date"`
	CreatedBy         string  `json:"created_by"`
}

func (p *BillingHandler) Create(c *gin.Context) {
	var b BillingDTO
	if err := c.ShouldBindJSON(&b); err != nil {
		c.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}
	if err := p.useCase.CreateBilling(c,
		b.PsychologistEmail,
		b.PatientName,
		b.PatientPhone,
		b.PaymentDate,
		b.FirstSessionDate,
		b.CreatedBy,
		b.SessionsNumber,
		b.Price); err != nil {

		c.JSON(http.StatusInternalServerError, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusCreated, b)
}

func SetupBillingHandler(r *gin.Engine, useCase usecases.BillingUseCase) {
	handler := &BillingHandler{useCase: useCase}
	r.POST("/billing", handler.Create)
}
