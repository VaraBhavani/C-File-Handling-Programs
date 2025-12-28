// Create, Read, Update and Delete Student records using functions. //

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENTSFILE "AllStudentsRecords.dat" 

struct StudentDetails
{
	char Student_Reg_No[13];
	char Student_Name[20];
	int marks;
	char status; 
};
typedef struct StudentDetails StudentRecord;

FILE *fp_Student_Record;
char student_no[13];
StudentRecord Student;
int choice;

int addStudent();
int displayAllStudents();
int removeStudent();
int calculateGrade();
int updateStudentRecord();
int findStudentRecord(char *);

int main()
{
	
	while(1)
	{
		printf("\n1. Add Student\n2. Display all Students\n3. Remove Student\n4. Calculate Grade\n5. Update Student Details\n6. Exit\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);
		switch(choice)
		{
		case 1:
			addStudent();
			break;

		case 2:
			displayAllStudents();
			break;

		case 3:
			removeStudent();
			break;

		case 4:
			calculateGrade();
			break;

		case 5:
			updateStudentRecord();
			break;

		case 6:
			exit(0);

		}
	}
}

int findStudentRecord(char *student_no)
{
	fp_Student_Record = fopen(STUDENTSFILE, "rb+");
	while (fread(&Student, sizeof(Student), 1, fp_Student_Record))
	{
		if (strcmp(Student.Student_Reg_No, student_no) == 0)
		{
			fseek(fp_Student_Record, -sizeof(Student), SEEK_CUR);
			return 1;
		}
	}
	fclose(fp_Student_Record);
	return 0;
}

int addStudent()
{
	fp_Student_Record = fopen(STUDENTSFILE, "ab");
	printf("Enter Student Registration Number: ");
	scanf("%s", Student.Student_Reg_No);
	printf("Enter Student Name: ");
	scanf("%s", Student.Student_Name);
	printf("Enter marks of the Student: ");
	scanf("%d", &Student.marks);
	Student.status = '1';
	fwrite(&Student, sizeof(Student), 1, fp_Student_Record);
	fclose(fp_Student_Record);
	printf("Student details are added successfully. \n");
}

int displayAllStudents()
{
	fp_Student_Record = fopen(STUDENTSFILE, "rb");
	printf("All Students details are: \n\n");
	while (fread(&Student, sizeof(Student), 1, fp_Student_Record))
	{
		if (Student.status == '1')
		{
			printf("\nStudent Registration Number: %s\nStudent Name: %s\nStudent Marks:%d\n",Student.Student_Reg_No,Student.Student_Name,Student.marks);
		}
	}
	fclose(fp_Student_Record);
}

int removeStudent()
{
	char confirmation;
	printf("Enter student registration number: ");
	scanf("%s", student_no);
	printf("If you really want to remove Student then press 'y'. ");
	scanf(" %c", &confirmation);
	if(confirmation == 'y')
	{
		if(findStudentRecord(student_no))
		{
			Student.status = '0';
			fwrite(&Student, sizeof(Student), 1, fp_Student_Record);
			fclose(fp_Student_Record);
			printf("Student is removed successfully. \n");
		}
		else
		{
			printf("Student not found. \n");
		}	
	}
}

int calculateGrade()
{
	printf("Enter registration number to calculate grade: ");
	scanf("%s", student_no);
	if(findStudentRecord(student_no))
	{
		if(Student.marks >= 90)
            printf("Grade: A\n");
        else if(Student.marks >= 75)
            printf("Grade: B\n");
        else if(Student.marks >= 60)
            printf("Grade: C\n");
        else if(Student.marks >= 50)
            printf("Grade: D\n");
        else
            printf("Grade: F (Fail)\n");
        fclose(fp_Student_Record);
	}
	else
	{
		printf("Student not found. ");
	}

}

int updateStudentRecord()
{
	printf("Enter registration number to update: ");
	scanf("%s", student_no);
	if (findStudentRecord(student_no))
	{
		printf("1. Update Student name\n2. Update marks\n");
		printf("Choose your option: ");
		scanf("%d", &choice);
		if(choice == 1)
		{
			printf("Enter new Student name to update: ");
			scanf("%s", Student.Student_Name);
		}
		else if(choice == 2)
		{
			printf("Enter new marks to update: ");
			scanf("%d", &Student.marks);
		}
		fwrite(&Student, sizeof(Student), 1, fp_Student_Record);
		fclose(fp_Student_Record);
		printf("Student details are updated successfully. ");
	}
	else
	{
		printf("Student is not found. ");
	}
}