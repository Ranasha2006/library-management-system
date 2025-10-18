#include <stdio.h>
#include <stdlib.h>

struct book {
	int id;
	char name[50];
	char author[50];
	char title[50];
};

void add() {
	FILE *fp;
	struct book b;

	fp = fopen("library", "ab"); // Use "ab" for binary append
	if (fp == NULL) {
		printf("Error opening file\n");
		return;
	}

	printf("Enter the id number: ");
	scanf("%d", &b.id);

	printf("Enter the student name: ");
	scanf("%s", b.name); // Use fgets() for full name with spaces

	printf("Enter the author name: ");
	scanf("%s", b.author);

	printf("Enter the title of the book: ");
	scanf("%s", b.title);

	fwrite(&b, sizeof(b), 1, fp);
	fclose(fp);
}

void disp() {
	FILE *fp1;
	struct book b;

	fp1 = fopen("library", "rb");
	if (fp1 == NULL) {
		printf("Error opening file\n");
		return;
	}

	printf("\nid number\tname\t\tauthor\t\ttitle\n");
	printf("-----------------------------------------------------\n");

	while (fread(&b, sizeof(b), 1, fp1)) {
		printf("%d\t\t %s \t\t %s\t\t %s\n", b.id, b.name, b.author, b.title);
	}
	fclose(fp1);
}

void search() {
	FILE *fp2;
	struct book b;
	int id_to_search, found = 0;

	printf("\nEnter the id number you want to search: ");
	scanf("%d", &id_to_search);

	fp2 = fopen("library", "rb");
	if (fp2 == NULL) {
		printf("Error opening file\n");
		return;
	}

	while (fread(&b, sizeof(b), 1, fp2)) {
		if (b.id == id_to_search) {
			printf("\nBook Found:\n");
			printf("ID: %d\n", b.id);
			printf("Name: %s\n", b.name);
			printf("Author: %s\n", b.author);
			printf("Title: %s\n", b.title);
			found = 1;
			break;
		}
	}
	if (!found) {
		printf("ID %d not found in the file.\n", id_to_search);
	}
	fclose(fp2);
}

int main() {
	int choice;

	do {
		printf("\n\t---Select Your Choice----\n");
		printf("\t1. ADD\n\t2. DISPLAY\n\t3. SEARCH\n\t4. EXIT\n");
		printf("\nEnter your choice: ");
		scanf("%d", &choice);

		switch (choice) {
			case 1:
				add();
				break;
			case 2:
				disp();
				break;
			case 3:
				search();
				break;
			case 4:
				printf("Exiting program.\n");
				break;
			default:
				printf("Invalid input! Please try again.\n");
		}
	} while (choice != 4);

	return 0;
}
