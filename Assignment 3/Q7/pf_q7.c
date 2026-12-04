/* 
    Name: Hasan Ilyas Khan
    Roll No: 26k-2508
    Question 7: Convex hull using Dot and Line structs
   Method: gift wrapping (Jarvis march): start at the left-most point and
   keep choosing the next point so that every other point is on the left.  */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef struct { int type; double x; double y; } Dot;                  /* type 0 */
typedef struct { int type; double x1, y1; double x2, y2; } Line;       /* type 1 */

/* generic function from Q3 (only Dot and Line are needed here)
   propertyType: 0 = area, 1 = length/perimeter, 2 = distance from origin */
double calculateProperty(void *shapePtr, int propertyType)
{
    int type = *(int *)shapePtr;
    if (type == 0)
    {
        Dot *d = (Dot *)shapePtr;
        if (propertyType == 2)
            return sqrt(d->x * d->x + d->y * d->y);
        return 0;
    }
    if (type == 1)
    {
        Line *l = (Line *)shapePtr;
        if (propertyType == 1)
            return sqrt((l->x2 - l->x1) * (l->x2 - l->x1) +
                        (l->y2 - l->y1) * (l->y2 - l->y1));
        if (propertyType == 2)
        {
            double mx = (l->x1 + l->x2) / 2, my = (l->y1 + l->y2) / 2;
            return sqrt(mx * mx + my * my);
        }
        return 0;
    }
    return -1;
}

/* returns a dynamic array of hull edges; *hullEdgeCount gets its size */
Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount)
{
    int *hull = (int *)malloc(n * sizeof(int));   /* indices of hull points */
    int count = 0, start = 0, cur, next, i;
    double cross, dCur, dBest;
    Line *edges;
    /* find the left-most point (lowest y if tie) */
    for (i = 1; i < n; i++)
        if (points[i].x < points[start].x ||
            (points[i].x == points[start].x && points[i].y < points[start].y))
            start = i;
    cur = start;
    do
    {
        hull[count] = cur;
        count++;
        next = (cur + 1) % n;
        for (i = 0; i < n; i++)
        {
            if (i == cur)
                continue;
            /* cross product of (cur->next) and (cur->i) */
            cross = (points[next].x - points[cur].x) * (points[i].y - points[cur].y)
                  - (points[next].y - points[cur].y) * (points[i].x - points[cur].x);
            if (cross < -1e-9)           /* i is on the right of cur->next */
                next = i;
            else if (cross < 1e-9 && cross > -1e-9)   /* collinear: take the farther one */
            {
                dCur = (points[i].x - points[cur].x) * (points[i].x - points[cur].x) +
                       (points[i].y - points[cur].y) * (points[i].y - points[cur].y);
                dBest = (points[next].x - points[cur].x) * (points[next].x - points[cur].x) +
                        (points[next].y - points[cur].y) * (points[next].y - points[cur].y);
                if (dCur > dBest)
                    next = i;
            }
        }
        cur = next;
    } while (cur != start && count < n);

    /* build the edges: hull[k] -> hull[k+1], last one goes back to the first */
    edges = (Line *)malloc(count * sizeof(Line));
    for (i = 0; i < count; i++)
    {
        int p = hull[i];
        int q = hull[(i + 1) % count];
        edges[i].type = 1;
        edges[i].x1 = points[p].x;
        edges[i].y1 = points[p].y;
        edges[i].x2 = points[q].x;
        edges[i].y2 = points[q].y;
    }
    free(hull);
    *hullEdgeCount = count;
    return edges;
}

int main()
{
    FILE *fp;
    int n, i, edgeCount;
    Dot *points;
    Line *edges;
    double total = 0, len;
    fp = fopen("points.txt", "r");
    if (fp == NULL)
    {
        printf("Error: cannot open points.txt\n");
        return 1;
    }
    fscanf(fp, "%d", &n);
    if (n < 3)
    {
        printf("Error: need at least 3 points.\n");
        fclose(fp);
        return 1;
    }
    points = (Dot *)malloc(n * sizeof(Dot));
    for (i = 0; i < n; i++)
    {
        points[i].type = 0;
        fscanf(fp, "%lf,%lf", &points[i].x, &points[i].y);
    }
    fclose(fp);
    edges = computeConvexHull(points, n, &edgeCount);
    printf("Convex hull has %d edges:\n", edgeCount);
    for (i = 0; i < edgeCount; i++)
    {
        len = calculateProperty(&edges[i], 1);
        total = total + len;
        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f)  length = %.4f\n",
               i + 1, edges[i].x1, edges[i].y1, edges[i].x2, edges[i].y2, len);
    }
    printf("Total perimeter = %.4f\n", total);
    free(points);
    free(edges);
    return 0;
}