package api

import (
	"net/http"

	"github.com/gin-gonic/gin"
	"github.com/thalessathler/singular-monorepo/usecases"
)

type BillingAPI struct {
	usecase usecases.BillingUseCase
}

func NewBillingAPI(usecase usecases.BillingUseCase) *BillingAPI {
	return &BillingAPI{usecase}
}

func (b *BillingAPI) CreateBilling(c *gin.Context) {
	billingDTO := struct {
		SessionsAmount int     `json:"sessions_amount"`
		TotalPrice     float64 `json:"total_price"`
		PaymentDate    string  `json:"payment_date"`
		PsychologistID string  `json:"psychologist_id"`
		CustomerID     string  `json:"customer_id"`
		Office         string  `json:"office"`
	}{}
	if err := c.BindJSON(&billingDTO); err != nil {
		c.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}
	err := b.usecase.CreateBilling(
		billingDTO.SessionsAmount,
		billingDTO.TotalPrice,
		billingDTO.PaymentDate,
		billingDTO.PsychologistID,
		billingDTO.CustomerID,
		billingDTO.Office,
	)
	if err != nil {
		c.JSON(http.StatusInternalServerError, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusCreated, gin.H{"message": "Billing created successfully"})
}

func (b *BillingAPI) GetAllBillings(c *gin.Context) {
	active := c.Query("active") == "true"
	billings, err := b.usecase.GetAllBillings(active)
	if err != nil {
		c.JSON(http.StatusInternalServerError, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusOK, billings)
}

func (b *BillingAPI) GetBillingsByMonth(c *gin.Context) {
	month := c.Params.ByName("month")
	if month == "" {
		c.JSON(http.StatusBadRequest, gin.H{"error": "month is required"})
		return
	}
	billings, err := b.usecase.GetMonthlyBillings(month)
	if err != nil {
		c.JSON(http.StatusInternalServerError, gin.H{"error": err.Error()})
		return
	}
	c.JSON(http.StatusOK, billings)
}

func (b *BillingAPI) RegisterRoutes(r *gin.Engine) {
	r.POST("/billing", b.CreateBilling)
	r.GET("/billing", b.GetAllBillings)
	r.GET("/billing/:month", b.GetBillingsByMonth)
}
