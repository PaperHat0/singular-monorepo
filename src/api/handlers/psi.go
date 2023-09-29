package handlers

import (
	"net/http"

	"github.com/gin-gonic/gin"

	"github.com/thalessathler/singular-monorepo/src/usecases"
)

type PsiHandler struct {
	useCase usecases.PsiUseCase
}

type PsiDTO struct {
	Name               string `json:"name"`
	Phone              string `json:"phone"`
	RegistrationNumber string `json:"registration_number"`
	Email              string `json:"email"`
	PaymentNumber      string `json:"payment_number"`
}

func (p *PsiHandler) Create(c *gin.Context) {
	var psi PsiDTO
	if err := c.ShouldBindJSON(&psi); err != nil {
		c.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}
	if err := p.useCase.CreatePsi(c, psi.Name, psi.Phone, psi.RegistrationNumber, psi.Email, psi.PaymentNumber); err != nil {
		c.JSON(http.StatusInternalServerError, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusCreated, psi)
}

func (p *PsiHandler) GetAll(c *gin.Context) {
	psis, err := p.useCase.GetAll(c)
	if err != nil {
		c.JSON(http.StatusInternalServerError, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusOK, psis)
}

func (p *PsiHandler) GetOne(c *gin.Context) {
	email := c.Query("email")
	if email == "" {
		c.JSON(http.StatusBadRequest, gin.H{"error": "email is required"})
		return
	}
	psi, err := p.useCase.GetPsiByEmail(c, email)
	if err != nil {
		c.JSON(http.StatusInternalServerError, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusOK, psi)
}

func SetupPsiHandler(r *gin.Engine, useCase usecases.PsiUseCase) {
	handler := &PsiHandler{useCase: useCase}
	r.POST("/psi", handler.Create)
	r.GET("/psi/all", handler.GetAll)
	r.GET("/psi", handler.GetOne)
}
