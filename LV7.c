#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<ctype.h>

struct _Cvor;
typedef struct _Cvor* Position;

struct _Cvor
{
	int Element;
	Position Next;
};

int GetValueFromRange(int, int);
int Push(Position, int, int);
int Pop(Position, int);
void PrintList(Position, int);

void main(void)
{
	struct _Cvor S;
	char izbor = 0;
	int n = 0;
	int max = 0;

	S.Next = NULL;
	S.Element = -1;

	while (max < 5 || max > 20)
	{
		printf("\r\nUnesite velicinu stoga <5-20> : ");
		scanf_s(" %d", &max);

		if (max < 5 || max > 20)
		{
			printf("\r\nPogresan unos!");
		}
	}

	srand((unsigned)time(NULL));

	while (izbor != 'K' && izbor != 'k')
	{
		printf("\r\n\t\t********************");
		printf("\r\n\t\t***   IZBORNIK   ***");
		printf("\r\n\t\t********************");
		printf("\r\n");
		printf("\r\n\t\t1.\tPush na stog");
		printf("\r\n\t\t2.\tPop sa stoga");
		printf("\r\n\t\tk.\tKraj programa");
		printf("\r\n\r\nIzbor : ");
		scanf_s(" %c", &izbor, 1);

		switch (izbor)
		{
		case '1':
			if (n < max)
				n = Push(&S, GetValueFromRange(0, 10000), n);
			else
				printf("\r\nStog je popunjen!\r\n");

			PrintList(S.Next, n);
			break;

		case '2':
			if (n > 0)
				n = Pop(&S, n);
			else
				printf("\r\nStog je prazan!\r\n");

			PrintList(S.Next, n);
			break;

		case 'K':
		case 'k':
			printf("\r\nBye bye!\r\n");
			break;

		default:
			printf("\r\nPogresan izbor!\r\npokusajte ponovno.\r\n\r\n");
		}
	}

	while (S.Next != NULL)
		Pop(&S, n--);
}

int GetValueFromRange(int min, int max)
{
	return rand() % (max - min + 1) + min;
}

int Push(Position P, int x, int n)
{
	Position q;
	Position last;

	q = (Position)malloc(sizeof(struct _Cvor));

	if (q == NULL)
		return n;

	q->Element = x;

	if (P->Next == NULL)
	{
		P->Next = q;
		q->Next = q;
	}
	else
	{
		last = P->Next;

		while (last->Next != P->Next)
			last = last->Next;

		q->Next = P->Next;
		P->Next = q;
		last->Next = q;
	}

	printf("\r\nNa stog se sprema %d.", x);

	return n + 1;
}

int Pop(Position P, int n)
{
	Position tmp;
	Position last;

	if (P->Next == NULL)
	{
		printf("\r\nStog je prazan.");
		return n;
	}

	tmp = P->Next;

	printf("\r\nSa stoga se skida %d.", tmp->Element);

	if (tmp->Next == tmp)
	{
		P->Next = NULL;
	}
	else
	{
		last = tmp;

		while (last->Next != tmp)
			last = last->Next;

		P->Next = tmp->Next;
		last->Next = P->Next;
	}

	free(tmp);

	return n - 1;
}

void PrintList(Position P, int n)
{
	printf("\r\n\r\nU stogu se nalaze %d elemenata:\r\n", n);

	while (n > 0)
	{
		printf(" %d", P->Element);
		P = P->Next;
		n--;
	}
}