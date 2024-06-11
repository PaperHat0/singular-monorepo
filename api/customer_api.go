package api

import (
	"net/http"

	"github.com/gin-gonic/gin"
	"github.com/thalessathler/singular-monorepo/usecases"
)

type CustomerAPI struct {
	usecase usecases.CustomerUseCase
}

func NewCustomerAPI(usecase usecases.CustomerUseCase) *CustomerAPI {
	return &CustomerAPI{usecase}
}

func (c *CustomerAPI) GetByID(ct *gin.Context) {
	id := ct.Param("id")
	if id == "" {
		ct.JSON(http.StatusBadRequest, gin.H{"error": "ID is required"})
	}
	customer, err := c.usecase.GetCustomerByID(id)
	if err != nil {
		ct.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}
	ct.JSON(http.StatusOK, gin.H{"data": customer})
}

var a = NewCustomerAPI(nil)

func (c *CustomerAPI) Create(ct *gin.Context) {
	customerDTO := struct {
		Name  string `json:"name"`
		Phone string `json:"phone"`
	}{}
	if err := ct.ShouldBindJSON(&customerDTO); err != nil {
		ct.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}
	err := c.usecase.CreateCustomer(customerDTO.Name, customerDTO.Phone)
	if err != nil {
		ct.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}
	ct.JSON(http.StatusCreated, gin.H{"message": "Customer created successfully"})
}

func (c *CustomerAPI) GetAll(ct *gin.Context) {
	customers, err := c.usecase.GetAllCustomers()
	if err != nil {
		ct.JSON(http.StatusBadRequest, gin.H{"error": err.Error()})
		return
	}
	ct.JSON(http.StatusOK, customers)
}

func (c *CustomerAPI) RegisterRoutes(r *gin.Engine) {
	r.GET("/customers/:id", c.GetByID)
	r.POST("/customers", c.Create)
	r.GET("/customers", c.GetAll)
}
