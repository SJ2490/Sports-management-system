#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* =====================================================================
   Amity University Sports Management System (AmiSMS)
   Course: CSCI215 - Data Structures and Algorithm
   Authors: Syed Faizan Shah (AUD31257), Syed Jaabir (AUD31013)
   Faculty: Dr. Ved Prakash Mishra
   Date: 25/01/2026
   ===================================================================== */

#define MAX_STUDENTS  100
#define NUM_SPORTS    11
#define NUM_GENDERS   2
#define NUM_FACILITIES 8
#define INF           9999

/* ── Data Structures ─────────────────────────────────────────────────── */

struct Student {
    char id[6];
    char name[50];
    char gender[10];
    char field[50];
};

struct Student studentList[MAX_STUDENTS];
int totalStudents = 0;
int playTime[MAX_STUDENTS][NUM_SPORTS];
int genderGraph[NUM_GENDERS][NUM_SPORTS];

char sportNames[NUM_SPORTS][25] = {
    "Football", "Basketball (Indoor)", "Basketball (Outdoor)",
    "Badminton", "Table Tennis", "Volleyball",
    "Cricket Nets", "Tennis", "Padel",
    "Athletics Track", "Gym"
};

char facilityNames[NUM_FACILITIES][30] = {
    "Football Field", "Indoor Complex", "Basketball Court (Outdoor)",
    "Cricket Nets", "Tennis Court", "Padel Court", "Athletics Track", "Gym"
};

/* Weighted adjacency matrix — approximate walking times (minutes) between facilities.
   Order: FF  IC   BO   CN   TC   PC   AT   G  */
float facilityGraph[NUM_FACILITIES][NUM_FACILITIES] = {
    {0,    1.5, 2,   0.5, 1.5, 1.5, 0.5, 3.5},
    {1.5,  0,   3.5, 1.5, 2.5, 2.5, 1,   2  },
    {2,    3.5, 0,   2.5, 0.5, 0.5, 1.5, 5  },
    {0.5,  1.5, 2,   0,   1.5, 1.5, 0.5, 3.5},
    {1.5,  2.5, 0.5, 2,   0,   0.25,1,   4.5},
    {1.5,  2.5, 0.5, 2,   0.25,0,   1,   4.5},
    {0.5,  1,   1.5, 0.5, 1,   1,   0,   3  },
    {3.5,  2,   5,   3.5, 4.5, 4.5, 3.5, 0  }
};

/* ── Utility Functions ───────────────────────────────────────────────── */

/* Validates that an AUD ID is exactly 5 numeric digits */
int isValidID(char id[]) {
    if (strlen(id) != 5) return 0;
    for (int i = 0; i < 5; i++)
        if (!isdigit(id[i])) return 0;
    return 1;
}

/* Returns gender index: Male = 0, Female = 1 */
int getGenderIndex(char gender[]) {
    return strcmp(gender, "Male") == 0 ? 0 : 1;
}

/* Converts hours and minutes to total minutes */
int toMinutes(int h, int m) {
    return h * 60 + m;
}

/* ── Student Management ──────────────────────────────────────────────── */

/* Binary search — requires list sorted by AUD ID.
   Returns index of student or -1 if not found. O(log n) */
int searchStudentByID(char id[]) {
    int low = 0, high = totalStudents - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        int cmp = strcmp(studentList[mid].id, id);
        if (cmp == 0) return mid;
        else if (cmp < 0) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

/* Insertion sort — inserts a new student in sorted order by AUD ID.
   Keeps the list sorted so binary search always works. O(n) per insert */
void insertStudentSorted(struct Student s) {
    int i = totalStudents - 1;
    while (i >= 0 && strcmp(studentList[i].id, s.id) > 0) {
        studentList[i + 1] = studentList[i];
        for (int j = 0; j < NUM_SPORTS; j++)
            playTime[i + 1][j] = playTime[i][j];
        i--;
    }
    studentList[i + 1] = s;
    for (int j = 0; j < NUM_SPORTS; j++)
        playTime[i + 1][j] = 0;
    totalStudents++;
}

void addStudent() {
    struct Student s;
    printf("\nEnter AUD ID (5 digits): ");
    scanf("%s", s.id);

    if (!isValidID(s.id)) {
        printf("Invalid ID.\n");
        return;
    }
    if (searchStudentByID(s.id) != -1) {
        printf("ID already exists\n");
        return;
    }
    if (totalStudents >= MAX_STUDENTS) {
        printf("Student list is full.\n");
        return;
    }

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);
    printf("Enter Gender (Male/Female): ");
    scanf("%s", s.gender);
    printf("Enter field of study: ");
    scanf(" %[^\n]", s.field);

    insertStudentSorted(s);
    printf("Student added successfully.\n");
}

void searchStudent() {
    char id[6];
    printf("\nEnter AUD ID: ");
    scanf("%s", id);

    int idx = searchStudentByID(id);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("\nAUD ID: %s\nName: %s\nGender: %s\nField: %s\n",
           studentList[idx].id, studentList[idx].name,
           studentList[idx].gender, studentList[idx].field);
    printf("Sports Usage:\n");
    int found = 0;
    for (int j = 0; j < NUM_SPORTS; j++) {
        if (playTime[idx][j] > 0) {
            printf("  - %-22s : %d minutes\n", sportNames[j], playTime[idx][j]);
            found = 1;
        }
    }
    if (!found) printf("  No usage recorded yet.\n");
}

void removeStudent() {
    char id[6];
    printf("\nEnter AUD ID: ");
    scanf("%s", id);

    int idx = searchStudentByID(id);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }

    /* Subtract this student's play time from gender totals before removing */
    int g = getGenderIndex(studentList[idx].gender);
    for (int j = 0; j < NUM_SPORTS; j++)
        genderGraph[g][j] -= playTime[idx][j];

    /* Shift remaining records down */
    for (int i = idx; i < totalStudents - 1; i++) {
        studentList[i] = studentList[i + 1];
        for (int j = 0; j < NUM_SPORTS; j++)
            playTime[i][j] = playTime[i + 1][j];
    }
    totalStudents--;
    printf("Student removed.\n");
}

/* ── Sports Usage Tracking ───────────────────────────────────────────── */

void recordUsage() {
    char id[6];
    int sport, hIn, mIn, hOut, mOut;

    printf("\nEnter AUD ID: ");
    scanf("%s", id);

    int idx = searchStudentByID(id);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("Select Sport:\n");
    for (int i = 0; i < NUM_SPORTS; i++)
        printf("%d. %s\n", i + 1, sportNames[i]);
    scanf("%d", &sport);

    if (sport < 1 || sport > NUM_SPORTS) {
        printf("Invalid sport selection.\n");
        return;
    }
    sport--;

    printf("Enter Time In  (HH MM): ");
    scanf("%d %d", &hIn, &mIn);
    printf("Enter Time Out (HH MM): ");
    scanf("%d %d", &hOut, &mOut);

    int mins = toMinutes(hOut, mOut) - toMinutes(hIn, mIn);
    if (mins <= 0) {
        printf("Invalid time range!\n");
        return;
    }

    playTime[idx][sport] += mins;
    int g = getGenderIndex(studentList[idx].gender);
    genderGraph[g][sport] += mins;
    printf("Recorded: %d minutes added.\n", mins);
}

void showTotalSportMinutes() {
    printf("\nMinutes played per Sport:\n");
    for (int s = 0; s < NUM_SPORTS; s++) {
        int total = 0;
        for (int i = 0; i < totalStudents; i++)
            total += playTime[i][s];
        printf("  %-22s : %d minutes\n", sportNames[s], total);
    }
}

/* ── Dijkstra's Shortest Path ────────────────────────────────────────── */

/* Helper: returns index of unvisited node with smallest distance */
int minDist(float dist[], int visited[]) {
    float min = INF;
    int idx = -1;
    for (int i = 0; i < NUM_FACILITIES; i++) {
        if (!visited[i] && dist[i] < min) {
            min = dist[i];
            idx = i;
        }
    }
    return idx;
}

/* Recursively prints path from source to v using parent array */
void printPath(int parent[], int v) {
    if (parent[v] == -1) {
        printf("%s", facilityNames[v]);
        return;
    }
    printPath(parent, parent[v]);
    printf(" -> %s", facilityNames[v]);
}

/* Dijkstra's algorithm on adjacency matrix — O(f^2) where f = facilities */
void dijkstraPath(int src, int dest) {
    if (src == dest) {
        printf("\nShortest path from %s to %s:\n", facilityNames[src], facilityNames[dest]);
        printf("Total walking time: 0 minutes\n");
        return;
    }

    float dist[NUM_FACILITIES];
    int   visited[NUM_FACILITIES];
    int   parent[NUM_FACILITIES];

    for (int i = 0; i < NUM_FACILITIES; i++) {
        dist[i]    = INF;
        visited[i] = 0;
        parent[i]  = -1;
    }
    dist[src] = 0;

    for (int i = 0; i < NUM_FACILITIES - 1; i++) {
        int u = minDist(dist, visited);
        if (u == -1) break;
        visited[u] = 1;

        for (int v = 0; v < NUM_FACILITIES; v++) {
            if (!visited[v] && facilityGraph[u][v] > 0 &&
                dist[u] + facilityGraph[u][v] < dist[v]) {
                dist[v]   = dist[u] + facilityGraph[u][v];
                parent[v] = u;
            }
        }
    }

    if (dist[dest] == INF) {
        printf("\nNo path exists from %s to %s.\n",
               facilityNames[src], facilityNames[dest]);
    } else {
        printf("\nShortest path from %s to %s:\n",
               facilityNames[src], facilityNames[dest]);
        printPath(parent, dest);
        printf("\n%.1f minutes\n", dist[dest]);
    }
}

/* ── Activity Planning (Greedy Nearest-Facility) ─────────────────────── */

/* Maps a sport index to its corresponding facility index */
int sportToFacility(int sport) {
    switch (sport) {
        case 0:  return 0; /* Football        -> Football Field      */
        case 1:
        case 3:
        case 4:
        case 5:  return 1; /* Indoor sports   -> Indoor Complex      */
        case 2:  return 2; /* Basketball Out  -> Basketball Court    */
        case 6:  return 3; /* Cricket Nets    -> Cricket Nets        */
        case 7:  return 4; /* Tennis          -> Tennis Court        */
        case 8:  return 5; /* Padel           -> Padel Court         */
        case 9:  return 6; /* Athletics Track -> Athletics Track     */
        case 10: return 7; /* Gym             -> Gym                 */
        default: return -1;
    }
}

/* Greedy nearest-facility approach with Dijkstra for inter-facility distances.
   Suggests an efficient visit order for selected sports. O(k * f^2) */
void planActivities() {
    int n, selected[NUM_SPORTS];

    printf("\nEnter number of activities to plan: ");
    scanf("%d", &n);
    if (n < 1 || n > NUM_SPORTS) {
        printf("Invalid number.\n");
        return;
    }

    printf("Select activities by number:\n");
    for (int i = 0; i < NUM_SPORTS; i++)
        printf("%d. %s\n", i + 1, sportNames[i]);
    for (int i = 0; i < n; i++) {
        scanf("%d", &selected[i]);
        selected[i]--;
    }

    /* Collect unique facilities for the selected sports */
    int facilitiesToVisit[NUM_SPORTS], facCount = 0;
    for (int i = 0; i < n; i++) {
        int f = sportToFacility(selected[i]);
        int exists = 0;
        for (int j = 0; j < facCount; j++)
            if (facilitiesToVisit[j] == f) { exists = 1; break; }
        if (!exists) facilitiesToVisit[facCount++] = f;
    }

    printf("\nSelect starting facility:\n");
    for (int i = 0; i < facCount; i++)
        printf("%d. %s\n", i + 1, facilityNames[facilitiesToVisit[i]]);
    int start;
    scanf("%d", &start);

    int visited[NUM_FACILITIES] = {0};
    int current = facilitiesToVisit[start - 1];
    visited[current] = 1;

    printf("\nSuggested Activity Route:\n%s", facilityNames[current]);

    for (int remaining = facCount - 1; remaining > 0; remaining--) {
        float minDistVal = INF;
        int   next = -1;

        for (int i = 0; i < facCount; i++) {
            int f = facilitiesToVisit[i];
            if (!visited[f]) {
                /* Run Dijkstra from current to find distance to f */
                float dist[NUM_FACILITIES];
                int   vis[NUM_FACILITIES]    = {0};
                int   parent[NUM_FACILITIES];
                for (int j = 0; j < NUM_FACILITIES; j++) {
                    dist[j]   = INF;
                    parent[j] = -1;
                }
                dist[current] = 0;
                for (int j = 0; j < NUM_FACILITIES - 1; j++) {
                    int u = minDist(dist, vis);
                    if (u == -1) break;
                    vis[u] = 1;
                    for (int v = 0; v < NUM_FACILITIES; v++) {
                        if (!vis[v] && facilityGraph[u][v] > 0 &&
                            dist[u] + facilityGraph[u][v] < dist[v]) {
                            dist[v]   = dist[u] + facilityGraph[u][v];
                            parent[v] = u;
                        }
                    }
                }
                if (dist[f] < minDistVal) {
                    minDistVal = dist[f];
                    next = f;
                }
            }
        }
        printf(" -> %s", facilityNames[next]);
        current = next;
        visited[next] = 1;
    }
    printf("\n");
}

/* ── Main Menu ───────────────────────────────────────────────────────── */

int main() {
    int choice;
    do {
        printf("\n===== AMITY UNIVERSITY SPORTS MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Record Usage\n");
        printf("3. Search Student\n");
        printf("4. Remove Student\n");
        printf("5. View Shortest path between Facilities\n");
        printf("6. Plan Activities\n");
        printf("7. Minutes played per sport\n");
        printf("8. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent();          break;
            case 2: recordUsage();         break;
            case 3: searchStudent();       break;
            case 4: removeStudent();       break;
            case 5: {
                int src, dest;
                printf("\nSelect Source Facility:\n");
                for (int i = 0; i < NUM_FACILITIES; i++)
                    printf("%d. %s\n", i + 1, facilityNames[i]);
                scanf("%d", &src);

                printf("\nSelect Destination Facility:\n");
                for (int i = 0; i < NUM_FACILITIES; i++)
                    printf("%d. %s\n", i + 1, facilityNames[i]);
                scanf("%d", &dest);

                dijkstraPath(src - 1, dest - 1);
                break;
            }
            case 6: planActivities();          break;
            case 7: showTotalSportMinutes();   break;
            case 8: printf("Exiting...\n");    break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 8);

    return 0;
}
