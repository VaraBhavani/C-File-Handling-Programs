//  Create, Read, Update and Delete Student records using functions. //

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EMPLOYEEFILE "EmployeesRecords.dat"

struct  EmployeeRecords
{
	char Employee_Id[10];
	char Employee_name[20];
	int salary;
	char status;
};
typedef struct EmployeeRecords EmployeeDetails;

FILE *fp_Employee;
EmployeeDetails Employee;
char employee_id[10];
int Option;

int addEmployee();
int displayAllEmployees();
int removeEmployee();
int updateEmployee();
int incrementSalary();
int findEmployee(char *);

int main()
{
	while(1)
	{
		printf("\n1. Add Employee\n2. Display All Employees\n3. Remove Employee\n4. Update Employee\n5. Increment Salary\n6. Exit\n");
		printf("Enter your Choice: ");
		scanf("%d", &Option);
		switch(Option)
		{
		case 1:
			addEmployee();
			break;
		case 2:
			displayAllEmployees();
			break;
		case 3:
			removeEmployee();
			break;
		case 4:
			updateEmployee();
			break;
		case 5:
			incrementSalary();
			break;
		case 6:
			exit(0);

		default:
			printf("your choice is not valid. ");
		}
	}
}

int addEmployee()
{
	fp_Employee = fopen(EMPLOYEEFILE, "ab");
	printf("Enter Employee Id: ");
	scanf("%s", Employee.Employee_Id);
	printf("Enter Employee Name: ");
	scanf("%s", Employee.Employee_name);
	printf("Enter Employee Salary: ");
	scanf("%d", &Employee.salary);
	Employee.status = '1';
	fwrite(&Employee, sizeof(Employee), 1, fp_Employee);
	fclose(fp_Employee);
	printf("Employee is added successfully. ");
}

int displayAllEmployees()
{
	fp_Employee = fopen(EMPLOYEEFILE, "rb");
	printf("All Employees details are: \n\n");
	while (fread(&Employee, sizeof(Employee), 1, fp_Employee))
	{
		if (Employee.status == '1')
		{
			printf("\nEmployee Id: %s\nEmployee Name: %s\nEmployee Salary:%d\n",Employee.Employee_Id,Employee.Employee_name,Employee.salary);
		}
	}
	fclose(fp_Employee);
}

int findEmployee(char *employee_id)
{
	fp_Employee = fopen(EMPLOYEEFILE, "rb+");
	while(fread(&Employee, sizeof(Employee), 1, fp_Employee))
	{
		if(strcmp(Employee.Employee_Id, employee_id) == 0 && Employee.status == '1')
		{
			fseek(fp_Employee, -sizeof(Employee), SEEK_CUR);
			return 1;
		}
	}
	fclose(fp_Employee);
	return 0;
}

int removeEmployee()
{
	char confirmation;
	printf("Enter Employee Number to remove Employee: ");
	scanf("%s", employee_id);
	if(findEmployee(employee_id))
	{
		printf("If you really want to remove employee then press 'y'. ");
		scanf(" %c", &confirmation);
		if(confirmation == 'y')
		{
			Employee.status = '0';
			fwrite(&Employee, sizeof(Employee), 1, fp_Employee);
			fclose(fp_Employee);
			printf("Employee is removed successfully. ");
		}
	}
	else
	{
		printf("Employee not found. ");
	}
}

int updateEmployee()
{
	printf("Enter Employee Id to update: ");
	scanf("%s", employee_id);
	if(findEmployee(employee_id))
	{
		printf("1. Update Employee Name\n2. Update Employee Salary\n");
		printf("Enter Your Option: ");
		scanf("%d", &Option);
		if(Option == 1)
		{
			printf("Enter new Employee Name to Update: ");
			scanf("%s", Employee.Employee_name);
		}
		else if(Option == 2)
		{
			printf("Enter Employee Salary to update: ");
			scanf("%d", &Employee.salary);
		}
		fwrite(&Employee, sizeof(Employee), 1, fp_Employee);
		fclose(fp_Employee);
		printf("Employee details are updated successfully. \n");
	}
	else
	{
		printf("Employee not found. ");
	}
}

int incrementSalary()
{
	int Amount;
	printf("Enter Employee Number to Increment Salary: ");
	scanf("%s", employee_id);
	if(findEmployee(employee_id))
	{
		printf("Enter Amount to Increment Salary: ");
		scanf("%d", &Amount);
		Employee.salary = Employee.salary + Amount;
		fwrite(&Employee, sizeof(Employee), 1, fp_Employee);
		printf("salary %d is Increment successfully. \n", Amount);
		fclose(fp_Employee);
	}
	else
	{
		printf("Employee not found. ");
	}
}