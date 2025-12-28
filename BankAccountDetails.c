// Read, save and show account details of a customer based on user Choice //

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "customerAccountDetails.dat"

struct CustomerDetails
{
	char Account_Number[15];
	char Customer_Name[20];
	int Account_Balance;
	char status;
};
typedef struct CustomerDetails UserDetails;

int saveRecord();
int showAllRecords();
int updateRecord();
int deleteRecord();
int depositAmount();
int withdrawAmount();
int findAccount(char check_Account_Number[15]);

FILE *fp_Account;
UserDetails Customer;
char Account_Number[15];
int Amount;

int main()
{
	int option;
	while(1)
	{
		printf("1. Save Record \n2. Show All Records \n3. Update Record \n4. Delete Record\n5. Deposit Amount\n6. Withdraw Amount\n7. Exit\n");
		printf("Enter your option: ");
		scanf("%d", &option);
		switch(option)
		{
		case 1:
			saveRecord();
			break;

		case 2:
			showAllRecords();
			break;

		case 3:
			updateRecord();
			break;

		case 4:
			deleteRecord();
			break;

		case 5:
			depositAmount();
			break;

		case 6:
			withdrawAmount();
			break;

		case 7:
			exit(0);

		default:
			printf("Your option is not valid. ");
		}
	}
}
	

int findAccount(char check_Account_Number[15])
{
	fp_Account = fopen(FILENAME, "rb+"); 
	while(fread(&Customer, sizeof(Customer), 1, fp_Account)) 
	{
		if(strcmp(check_Account_Number, Customer.Account_Number) == 0 && Customer.status == '1') 
		{ 
			fseek(fp_Account, -sizeof(Customer), SEEK_CUR);
			return 1;
		} 
	}
	fclose(fp_Account);
	return 0;
}


int saveRecord()
{
	fp_Account = fopen(FILENAME,"ab");
	printf("Enter Account Number: ");
	scanf("%s", Customer.Account_Number);
	printf("Enter Customer Name: ");
	scanf("%s", Customer.Customer_Name);
	printf("Enter Account Balance: ");
	scanf("%d", &Customer.Account_Balance);
	Customer.status = '1';
	fwrite(&Customer, sizeof(Customer), 1, fp_Account);
	fclose(fp_Account);
	printf("Your record is saved successfully. \n");
}

int showAllRecords()
{
	// int counter;
	fp_Account = fopen(FILENAME,"rb");
	// fseek(fp_Account, 0, SEEK_END);
	// int size = ftell(fp_Account);
	// fseek(fp_Account, 0, SEEK_SET);
	//int recordsCount = size / sizeof(Customer);
	//for (counter = 0; counter < recordsCount; counter++)
	printf("All customers account details are: \n");
	while (fread(&Customer, sizeof(Customer), 1, fp_Account))
	{
		//fread(&Customer, sizeof(Customer), 1, fp_Account);
		if(Customer.status == '1')
		{
			//printf("\nThe Customer %d Details are:\n", counter + 1);
			printf("\nCustomer Name: %s\nAccount Number: %s\nBalance Amount: %d\n",Customer.Customer_Name,Customer.Account_Number,Customer.Account_Balance);
		}
	}
	fclose(fp_Account);
}

int updateRecord()
{
	int Option;
	printf("Enter Account Number of Customer whom you want to update: ");
	scanf("%s", Account_Number);
	if(findAccount(Account_Number))
	{
		printf("1. Update Customer Name\n2. Update Bank Balance\n");
		printf("Enter Your Option: ");
		scanf("%d", &Option);
		if(Option == 1)
		{
			printf("Enter new Customer Name to Update: ");
			scanf("%s", Customer.Customer_Name);
		}
		else if(Option == 2)
		{
			printf("Enter Balance Amount to update: ");
			scanf("%d", &Customer.Account_Balance);
		}
		fwrite(&Customer, sizeof(Customer), 1, fp_Account);
		fclose(fp_Account);
		printf("Your details are updated successfully. \n");
	}
	else
	{
		printf("Account not found. ");
	}
}

int deleteRecord()
{
	char confirmation;
	printf("Enter Account Number which you want to delete: ");
	scanf("%s", Account_Number);
	if(findAccount(Account_Number))
	{
		printf("If you really want to close this account press 'y'. ");
		scanf(" %c", &confirmation);
		if(confirmation == 'y')
		{
			Customer.status = '0';
	    	fwrite(&Customer, sizeof(Customer), 1, fp_Account);
	    	fclose(fp_Account);
			printf("Your Account is closed successfully.\n ");
		}
	}
	else
	{
		printf("Account is not found. \n");
	}
	
}
int depositAmount()
{
	printf("Enter Account Number to deposit Amount: ");
	scanf("%s", Account_Number);
	if(findAccount(Account_Number))
	{
		printf("Enter Amount to deposit: ");
		scanf("%d", &Amount);
		Customer.Account_Balance = Customer.Account_Balance + Amount;
		fwrite(&Customer, sizeof(Customer), 1, fp_Account);
		printf("Amount %d is deposited successfully. \n", Amount);
		fclose(fp_Account);
	}
	else
	{
		printf("Account not found. ");
	}
}

int withdrawAmount()
{
	printf("Enter Account Number to withdraw Amount: ");
	scanf("%s", Account_Number);
	if(findAccount(Account_Number))
	{
		printf("Enter Amount to withdraw: ");
		scanf("%d", &Amount);
		if(Customer.Account_Balance >= Amount)
		{
			Customer.Account_Balance = Customer.Account_Balance - Amount;
			fwrite(&Customer, sizeof(Customer), 1, fp_Account);
			printf("Amount withdrawl successfully. \n");
		}
		else
		{
			printf("Insufficient Balance. ");
		}
		fclose(fp_Account);
	}
	else
	{
		printf("Account not found. ");
	}
}

