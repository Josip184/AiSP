#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct _student;
typedef struct _student* Position;

struct _student
{
	char ime[128];
	char prezime[128];
	int godina_rodenja;
	Position Next;
};

void Insert(Position P);
void PrintList(Position P);
void InsertEnd(Position P);
Position FindPrez(Position P);
void DeletePrez(Position P);
void InsertAfter(Position P);
void InsertBefore(Position P);
void SortList(Position P);
void WriteToFile(Position P);
void ReadFromFile(Position P);

Position InputStudent(void);
Position FindPrevByPrez(Position P, const char* prez);

int main()
{
	struct _student head;
	Position studentF = NULL;
	char izbor = 0;

	head.Next = NULL;

	while (izbor != 'K' && izbor != 'k')
	{
		printf("\n\t1. Unos na pocetak\n");
		printf("\t2. Ispis liste\n");
		printf("\t3. Unos na kraj\n");
		printf("\t4. Pronadji po prezimenu\n");
		printf("\t5. Izbrisi po prezimenu\n");
		printf("\t6. Unos iza odredenog elementa\n");
		printf("\t7. Unos ispred odredenog elementa\n");
		printf("\t8. Sortiraj po prezimenu\n");
		printf("\t9. Upisi listu u datoteku\n");
		printf("\t0. Citaj listu iz datoteke\n");
		printf("\tK. Izlaz iz programa\n");
		printf("\n\tIzbor: ");

		scanf(" %c", &izbor);

		switch (izbor)
		{
		case '1':
			Insert(&head);
			break;

		case '2':
			PrintList(head.Next);
			break;

		case '3':
			InsertEnd(&head);
			break;

		case '4':
			studentF = FindPrez(head.Next);

			if (studentF != NULL)
				printf("\nPronadjeni student: %s %s %d\n",
					studentF->ime,
					studentF->prezime,
					studentF->godina_rodenja);
			else
				printf("\nStudent nije pronadjen.\n");
			break;

		case '5':
			DeletePrez(&head);
			break;

		case '6':
			InsertAfter(&head);
			break;

		case '7':
			InsertBefore(&head);
			break;

		case '8':
			SortList(&head);
			break;

		case '9':
			WriteToFile(head.Next);
			break;

		case '0':
			ReadFromFile(&head);
			break;

		case 'k':
		case 'K':
			break;

		default:
			printf("\nPogresan izbor!\n");
			break;
		}
	}

	while (head.Next != NULL)
	{
		Position tmp = head.Next;
		head.Next = tmp->Next;
		free(tmp);
	}

	return 0;
}

Position InputStudent(void)
{
	Position q = (Position)malloc(sizeof(struct _student));

	if (q == NULL)
	{
		printf("\nGreska pri alokaciji memorije.\n");
		return NULL;
	}

	printf("Unesite ime, prezime i godinu rodjenja: ");

	if (scanf("%127s %127s %d", q->ime, q->prezime, &q->godina_rodenja) != 3)
	{
		printf("\nNeispravan unos.\n");
		free(q);
		return NULL;
	}

	q->Next = NULL;
	return q;
}

void Insert(Position P)
{
	Position q = InputStudent();

	if (q == NULL)
		return;

	q->Next = P->Next;
	P->Next = q;
}

void PrintList(Position P)
{
	if (P == NULL)
	{
		printf("\nLista je prazna!\n");
		return;
	}

	printf("\nStudenti u listi:\n");

	while (P != NULL)
	{
		printf("%s %s %d\n",
			P->ime,
			P->prezime,
			P->godina_rodenja);

		P = P->Next;
	}
}

void InsertEnd(Position P)
{
	while (P->Next != NULL)
		P = P->Next;

	Insert(P);
}

Position FindPrez(Position P)
{
	char prez[128];

	printf("\nUnesite prezime koje trazite: ");
	scanf("%127s", prez);

	while (P != NULL &&
		_stricmp(P->prezime, prez) != 0)
	{
		P = P->Next;
	}

	return P;
}

void DeletePrez(Position P)
{
	Position tmp;
	char prez[128];

	printf("\nUnesite prezime koje zelite izbrisati: ");
	scanf("%127s", prez);

	while (P->Next != NULL &&
		_stricmp(P->Next->prezime, prez) != 0)
	{
		P = P->Next;
	}

	tmp = P->Next;

	if (tmp != NULL)
	{
		P->Next = tmp->Next;

		printf("\nIz liste se brise: %s %s %d\n",
			tmp->ime,
			tmp->prezime,
			tmp->godina_rodenja);

		free(tmp);
	}
	else
	{
		printf("\nStudent s trazenim prezimenom nije pronadjen.\n");
	}
}

Position FindPrevByPrez(Position P, const char* prez)
{
	while (P->Next != NULL &&
		_stricmp(P->Next->prezime, prez) != 0)
	{
		P = P->Next;
	}

	return (P->Next != NULL) ? P : NULL;
}

/* a) Dodaje novi element IZA elementa s zadanim prezimenom */
void InsertAfter(Position P)
{
	char prez[128];
	Position prev, target, q;

	printf("\nUnesite prezime studenta IZA kojeg se unosi novi: ");
	scanf("%127s", prez);

	prev = FindPrevByPrez(P, prez);

	if (prev == NULL)
	{
		printf("\nStudent s trazenim prezimenom nije pronadjen.\n");
		return;
	}

	target = prev->Next;
	q = InputStudent();

	if (q == NULL)
		return;

	q->Next = target->Next;
	target->Next = q;
}

/* b) Dodaje novi element ISPRED elementa s zadanim prezimenom */
void InsertBefore(Position P)
{
	char prez[128];
	Position prev, q;

	printf("\nUnesite prezime studenta ISPRED kojeg se unosi novi: ");
	scanf("%127s", prez);

	prev = FindPrevByPrez(P, prez);

	if (prev == NULL)
	{
		printf("\nStudent s trazenim prezimenom nije pronadjen.\n");
		return;
	}

	q = InputStudent();

	if (q == NULL)
		return;

	q->Next = prev->Next;
	prev->Next = q;
}

void SortList(Position P)
{
	Position j, prev_j, temp, end = NULL;

	if (P->Next == NULL || P->Next->Next == NULL)
		return;

	while (P->Next != end)
	{
		prev_j = P;
		j = P->Next;

		while (j->Next != end)
		{
			if (_stricmp(j->prezime, j->Next->prezime) > 0)
			{
				temp = j->Next;
				prev_j->Next = temp;
				j->Next = temp->Next;
				temp->Next = j;

				j = temp;
			}

			prev_j = j;
			j = j->Next;
		}

		end = j;
	}

	printf("\nLista je sortirana po prezimenima.\n");
}

void WriteToFile(Position P)
{
	char filename[256];
	FILE* fp;

	printf("\nUnesite ime datoteke za upis: ");
	scanf("%255s", filename);

	fp = fopen(filename, "w");

	if (fp == NULL)
	{
		printf("\nGreska pri otvaranju datoteke.\n");
		return;
	}

	while (P != NULL)
	{
		fprintf(fp, "%s %s %d\n", P->ime, P->prezime, P->godina_rodenja);
		P = P->Next;
	}

	fclose(fp);
	printf("\nLista je upisana u datoteku %s.\n", filename);
}

void ReadFromFile(Position P)
{
	char filename[256];
	FILE* fp;
	Position q;
	int count = 0;

	printf("\nUnesite ime datoteke za citanje: ");
	scanf("%255s", filename);

	fp = fopen(filename, "r");

	if (fp == NULL)
	{
		printf("\nGreska pri otvaranju datoteke.\n");
		return;
	}

	while (P->Next != NULL)
		P = P->Next;

	for (;;)
	{
		q = (Position)malloc(sizeof(struct _student));

		if (q == NULL)
		{
			printf("\nGreska pri alokaciji memorije.\n");
			break;
		}

		if (fscanf(fp, "%127s %127s %d",
			q->ime, q->prezime, &q->godina_rodenja) != 3)
		{
			free(q);
			break;
		}

		q->Next = NULL;
		P->Next = q;
		P = q;
		count++;
	}

	fclose(fp);
	printf("\nProcitano studenata: %d\n", count);
}