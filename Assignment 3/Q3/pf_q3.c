/*
    Name: Hasan Ilyas Khan
    Roll No: 26K-2508

    Question 3: Polymorphic Geometry Engine

    Description:
    This program demonstrates polymorphism in C using void pointers.
    Different geometric shapes are stored in a single void pointer array.
    A common function calculates the area, perimeter/length, or distance
    from the origin depending on the type of shape.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Structure for a dot */
typedef struct
{
    int type;
    float x, y;
} Dot;

/* Structure for a line */
typedef struct
{
    int type;
    float x1, y1;
    float x2, y2;
} Line;

/* Structure for a triangle */
typedef struct
{
    int type;
    float x1, y1;
    float x2, y2;
    float x3, y3;
} Triangle;

/* Structure for a square */
typedef struct
{
    int type;
    float x, y;
    float side;
} Square;

/* Structure for a rectangle */
typedef struct
{
    int type;
    float x, y;
    float width;
    float height;
} Rectangle;

/* Function to calculate the distance between two points */
float distance(float x1, float y1, float x2, float y2)
{
    return sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2));
}

/* Function to calculate the required property of a shape */
float calculateProperty(void *ptr, int property)
{
    int type;
    /* Read the type stored as the first member of every structure */
    type = *(int *)ptr;
    /* Dot */
    if(type == 0)
    {
        Dot *d;
        d = (Dot *)ptr;
        if(property == 2)
            return distance(d->x, d->y, 0, 0);
        else
            return 0;
    }

    /* Line */
    else if(type == 1)
    {
        Line *l;
        l = (Line *)ptr;
        if(property == 1)
        {
            return distance(l->x1,l->y1,l->x2,l->y2);
        }
        else if(property == 2)
        {
            return distance((l->x1+l->x2)/2,
                            (l->y1+l->y2)/2,
                            0,0);
        }
        else
            return 0;
    }

    /* Triangle */
    else if(type == 2)
    {
        Triangle *t;
        t = (Triangle *)ptr;
        if(property == 0)
        {
            float area;
            /* Calculate triangle area */
            area = t->x1*(t->y2-t->y3)
                 + t->x2*(t->y3-t->y1)
                 + t->x3*(t->y1-t->y2);
            if(area < 0)
                area = -area;
            return area/2;
        }
        else if(property == 1)
        {
            /* Calculate triangle perimeter */
            return distance(t->x1,t->y1,t->x2,t->y2)
                 + distance(t->x2,t->y2,t->x3,t->y3)
                 + distance(t->x3,t->y3,t->x1,t->y1);
        }
        else
        {
            /* Calculate centroid distance from origin */
            return distance((t->x1+t->x2+t->x3)/3,
                            (t->y1+t->y2+t->y3)/3,
                            0,0);
        }
    }

    /* Square */
    else if(type == 3)
    {
        Square *s;
        s = (Square *)ptr;
        if(property == 0)
            return s->side * s->side;
        else if(property == 1)
            return 4 * s->side;
        else
            return distance(s->x + s->side/2,
                            s->y + s->side/2,
                            0,0);
    }

    /* Rectangle */
    else if(type == 4)
    {
        Rectangle *r;
        r = (Rectangle *)ptr;
        if(property == 0)
            return r->width * r->height;
        else if(property == 1)
            return 2 * (r->width + r->height);
        else
            return distance(r->x + r->width/2,
                            r->y + r->height/2,
                            0,0);
    }

    /* Invalid shape type */
    return -1;
}

int main()
{
    /* Array of void pointers to store different shapes */
    void *shapes[5];

    /* Names of all shapes */
    char *names[5] =
    {
        "Dot",
        "Line",
        "Triangle",
        "Square",
        "Rectangle"
    };
    int i;
    Dot *d;
    Line *l;
    Triangle *t;
    Square *s;
    Rectangle *r;

    /* Dynamically allocate memory for every shape */
    d = (Dot *)malloc(sizeof(Dot));
    l = (Line *)malloc(sizeof(Line));
    t = (Triangle *)malloc(sizeof(Triangle));
    s = (Square *)malloc(sizeof(Square));
    r = (Rectangle *)malloc(sizeof(Rectangle));

    /* Check whether memory allocation was successful */
    if(d == NULL || l == NULL || t == NULL ||
       s == NULL || r == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    /* Initialize Dot */
    d->type = 0;
    d->x = 3;
    d->y = 4;

    /* Initialize Line */
    l->type = 1;
    l->x1 = 0;
    l->y1 = 0;
    l->x2 = 6;
    l->y2 = 8;

    /* Initialize Triangle */
    t->type = 2;
    t->x1 = 0;
    t->y1 = 0;
    t->x2 = 4;
    t->y2 = 0;
    t->x3 = 0;
    t->y3 = 3;

    /* Initialize Square */
    s->type = 3;
    s->x = 1;
    s->y = 1;
    s->side = 5;

    /* Initialize Rectangle */
    r->type = 4;
    r->x = 2;
    r->y = 2;
    r->width = 6;
    r->height = 3;

    /* Store all shapes in a single void pointer array */
    shapes[0] = d;
    shapes[1] = l;
    shapes[2] = t;
    shapes[3] = s;
    shapes[4] = r;

    /* Display the properties of every shape */
    for(i = 0; i < 5; i++)
    {
        printf("%s\n", names[i]);
        printf("Area = %.2f\n",
               calculateProperty(shapes[i],0));
        printf("Perimeter/Length = %.2f\n",
               calculateProperty(shapes[i],1));
        printf("Distance = %.2f\n\n",
               calculateProperty(shapes[i],2));
    }

    /* Free all dynamically allocated memory */
    for(i = 0; i < 5; i++)
    {
        free(shapes[i]);
    }

    return 0;
}