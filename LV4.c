#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct _Cvor;
typedef struct _Cvor* Position;

struct _Cvor
{
    int Koeficijent;
    int Exponent;
    Position Next;
};

void AddTerm(Position, int, int);
void ReadPolynom(Position);
void PrintPolynom(Position);
void SumPolynom(Position, Position, Position);
void MulPolynom(Position, Position, Position);
void DeletePolynom(Position);

int main(void)
{
    struct _Cvor P, Q, S, M;
    P.Next = NULL;
    Q.Next = NULL;
    S.Next = NULL;
    M.Next = NULL;

    ReadPolynom(&P);
    ReadPolynom(&Q);
    printf("\r\n");

    printf("\r\nP(x) = ");
    PrintPolynom(P.Next);
    printf("\r\nQ(x) = ");
    PrintPolynom(Q.Next);

    printf("\r\n");
    SumPolynom(P.Next, Q.Next, &S);
    printf("\r\nS(x) = P(x) + Q(x) = ");
    PrintPolynom(S.Next);

    printf("\r\n");
    MulPolynom(P.Next, Q.Next, &M);
    printf("\r\nM(x) = P(x) * Q(x) = ");
    PrintPolynom(M.Next);
    printf("\r\n");

    DeletePolynom(&P);
    DeletePolynom(&Q);
    DeletePolynom(&S);
    DeletePolynom(&M);

    return 0;
}

void AddTerm(Position P, int koef, int exp)
{
    Position i = P;
    Position q;

    if (koef == 0)
        return;

    while (i->Next != NULL && i->Next->Exponent > exp)
        i = i->Next;

    if (i->Next != NULL && i->Next->Exponent == exp)
    {
        i->Next->Koeficijent += koef;
        if (i->Next->Koeficijent == 0)
        {
            q = i->Next;
            i->Next = q->Next;
            free(q);
        }
    }
    else
    {
        q = (Position)malloc(sizeof(struct _Cvor));
        if (q == NULL)
            return;
        q->Koeficijent = koef;
        q->Exponent = exp;
        q->Next = i->Next;
        i->Next = q;
    }
}

void ReadPolynom(Position P)
{
    char ime_dat[1024];
    FILE* stream = NULL;
    int koef, exp;

    printf("\r\nUnesite ime datoteke za citanje polinoma : ");
    scanf_s(" %s", ime_dat, 1024);

    fopen_s(&stream, ime_dat, "r");
    if (stream == NULL)
        printf("\r\nGreska! Datoteka %s nije otvorena.", ime_dat);
    else
    {
        while (fscanf_s(stream, " %d %d", &koef, &exp) == 2)
            AddTerm(P, koef, exp);
        fclose(stream);
    }
}

void PrintPolynom(Position P)
{
    bool first = true;

    if (P == NULL)
        printf("0");

    while (P != NULL)
    {
        int k = P->Koeficijent;
        int e = P->Exponent;
        int a = (k < 0) ? -k : k;

        if (first)
        {
            if (k < 0)
                printf("-");
        }
        else
        {
            if (k < 0)
                printf(" - ");
            else
                printf(" + ");
        }

        if (e == 0)
            printf("%d", a);
        else
        {
            if (a != 1)
                printf("%d", a);

            if (e == 1)
                printf("x");
            else if (e < 0)
                printf("x^(%d)", e);
            else
                printf("x^%d", e);
        }

        first = false;
        P = P->Next;
    }
    printf("\r\n");
}

void SumPolynom(Position P, Position Q, Position S)
{
    while (P != NULL)
    {
        AddTerm(S, P->Koeficijent, P->Exponent);
        P = P->Next;
    }

    while (Q != NULL)
    {
        AddTerm(S, Q->Koeficijent, Q->Exponent);
        Q = Q->Next;
    }
}

void MulPolynom(Position P, Position Q, Position M)
{
    Position j;

    while (P != NULL)
    {
        j = Q;
        while (j != NULL)
        {
            AddTerm(M, P->Koeficijent * j->Koeficijent, P->Exponent + j->Exponent);
            j = j->Next;
        }
        P = P->Next;
    }
}

void DeletePolynom(Position P)
{
    Position q;

    while (P->Next != NULL)
    {
        q = P->Next;
        P->Next = q->Next;
        free(q);
    }
}