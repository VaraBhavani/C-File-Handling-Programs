// Create, Read, Update and Delete Travelling records using functions. //

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TICKETFILE "TrainTickets.dat"

struct Travelling_Details
{
	char PNR_No[12];
	char passenger_name[20];
	int seat_no;
	char status;
};
typedef struct Travelling_Details Train_Ticket;

FILE *fp_Ticket;
Train_Ticket Ticket;
char pnr_no[12];
int choice;

int bookTicket();
int displayAllTickets();
int cancelTicket();
int updateTicket();
int findTicket(char *);

int main()
{
	while(1)
	{
		printf("\n------Train Ticket System------\n");
		printf("1. Book Ticket\n2. Display all Tickets\n3. Cancel Ticket\n4. Update Ticket\n5. Exit\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);
		switch(choice)
		{
		case 1:
			bookTicket();
			break;

		case 2:
			displayAllTickets();
			break;

		case 3:
			cancelTicket();
			break;

		case 4:
			updateTicket();
			break;

		case 5:
			exit(0);

		}
	}
}

int bookTicket()
{
	fp_Ticket = fopen(TICKETFILE, "ab");
	printf("Enter PNR(Passenger Name Record) Number: ");
	scanf("%s", Ticket.PNR_No);
	printf("Enter Passenger name: ");
	scanf("%s", Ticket.passenger_name);
	printf("Enter Seat Number: ");
	scanf("%d", &Ticket.seat_no);
	Ticket.status = '1';
	fwrite(&Ticket, sizeof(Ticket), 1, fp_Ticket);
	fclose(fp_Ticket);
	printf("Ticket booked successfully. \n");
}

int displayAllTickets()
{
	fp_Ticket = fopen(TICKETFILE, "rb");
	printf("\nALL BOOKED TICKETS ARE: \n");
	while(fread(&Ticket, sizeof(Ticket), 1, fp_Ticket))
	{
		if(Ticket.status == '1')
		{
			printf("\nPNR Number: %s\nPassenger Name: %s\nSeat Number: %d\n\n",Ticket.PNR_No,Ticket.passenger_name,Ticket.seat_no);
		}
	}
	fclose(fp_Ticket);
}

int cancelTicket()
{
	char confirmation;
	printf("Enter PNR number to cancel ticket: ");
	scanf("%s", pnr_no);
	printf("If you really want to cancel your ticket click 'y'. ");
	scanf(" %c", &confirmation);
	if(findTicket(pnr_no))
	{
		printf("If you really want to cancel your ticket click 'y'. ");
		scanf(" %c", &confirmation);
		if(confirmation == 'y')
		{
			Ticket.status = '0';
			fwrite(&Ticket, sizeof(Ticket), 1, fp_Ticket);
			fclose(fp_Ticket);
			printf("Your ticket is cancelled successfully. \n");
		}
		else
		{
			printf("Ticket not found. ");
		}
	}
}

int findTicket(char *pnr_no)
{
	fp_Ticket= fopen(TICKETFILE, "rb+");
	while(fread(&Ticket, sizeof(Ticket), 1, fp_Ticket))
	{
		if(strcmp(Ticket.PNR_No, pnr_no) == 0 && Ticket.status == '1')
		{
			fseek(fp_Ticket, -sizeof(Ticket), SEEK_CUR);
			return 1;
		}
	}
	fclose(fp_Ticket);
	return 0;
}

int updateTicket()
{
	printf("Enter PNR Number to update ticket details: ");
	scanf("%s", pnr_no);
	if(findTicket(pnr_no))
	{
		printf("1. Update passenger name\n2. update seat number\n ");
		printf("Choose your choice: ");
		scanf("%d", &choice);
		if(choice == 1)
		{
			printf("Enter New Name to update: ");
			scanf("%s", Ticket.passenger_name);
		}
		else if(choice == 2)
		{
			printf("Enter new seat number to update: ");
			scanf("%d", &Ticket.seat_no);
		}
		else
		{
			printf("Invalid Choice. ");
		}
		fwrite(&Ticket, sizeof(Ticket), 1, fp_Ticket);
		fclose(fp_Ticket);
		printf("Your details are updated successfully. ");
	}

}