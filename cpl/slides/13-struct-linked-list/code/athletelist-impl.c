/* athletelist-impl.c: 运动员名单（结构体数组版）参考实现 */
#include <stdio.h>
#include <string.h>

#define NAME_LEN 25
#define NATION_LEN 15
#define MAX_ATHLETES 100

struct athlete {
  char name[NAME_LEN + 1];
  int age;
  char gender;
  char sport;
  char nation[NATION_LEN + 1];
  int score;
};

struct athlete athletes[MAX_ATHLETES];
int num_athletes = 0;

int find_athlete(const char *name)
{
  for (int i = 0; i < num_athletes; i++) {
    if (strcmp(athletes[i].name, name) == 0)
      return i;
  }
  return -1;
}

void add_athlete(void)
{
  char name[NAME_LEN + 1];
  char nation[NATION_LEN + 1];
  int age, score;
  char gender, sport;

  printf("Enter athlete name: ");
  scanf(" %25[^\n]", name);

  if (find_athlete(name) != -1) {
    printf("Athlete already exists.\n");
    return;
  }
  if (num_athletes == MAX_ATHLETES) {
    printf("Athlete list is full.\n");
    return;
  }

  printf("Enter age: ");
  scanf("%d", &age);
  printf("Enter gender (M/F): ");
  scanf(" %c", &gender);
  printf("Enter sport (T/F/S/K/B): ");
  scanf(" %c", &sport);
  printf("Enter nation: ");
  scanf(" %15[^\n]", nation);
  printf("Enter score: ");
  scanf("%d", &score);

  strcpy(athletes[num_athletes].name, name);
  athletes[num_athletes].age = age;
  athletes[num_athletes].gender = gender;
  athletes[num_athletes].sport = sport;
  strcpy(athletes[num_athletes].nation, nation);
  athletes[num_athletes].score = score;
  num_athletes++;
}

void search_athlete(void)
{
  char name[NAME_LEN + 1];
  printf("Enter athlete name: ");
  scanf(" %25[^\n]", name);

  int i = find_athlete(name);
  if (i == -1) {
    printf("Athlete not found.\n");
    return;
  }

  printf("Name: %s\n", athletes[i].name);
  printf("Age: %d\n", athletes[i].age);
  printf("Gender: %c\n", athletes[i].gender);
  printf("Sport: %c\n", athletes[i].sport);
  printf("Nation: %s\n", athletes[i].nation);
  printf("Score: %d\n", athletes[i].score);
}

void update_score(void)
{
  char name[NAME_LEN + 1];
  int delta;

  printf("Enter athlete name: ");
  scanf(" %25[^\n]", name);

  int i = find_athlete(name);
  if (i == -1) {
    printf("Athlete not found.\n");
    return;
  }

  printf("Enter score delta: ");
  scanf("%d", &delta);
  athletes[i].score += delta;
}

void print_athletes(void)
{
  printf("Name       Age Gender Sport Nation   Score\n");
  for (int i = 0; i < num_athletes; i++) {
    printf("%-10s %-3d %-6c %-5c %-8s %d\n",
           athletes[i].name,
           athletes[i].age,
           athletes[i].gender,
           athletes[i].sport,
           athletes[i].nation,
           athletes[i].score);
  }
}

int main(void)
{
  char code;

  for (;;) {
    printf("Enter operation code: ");
    scanf(" %c", &code);
    switch (code) {
      case 'a': add_athlete(); break;
      case 's': search_athlete(); break;
      case 'u': update_score(); break;
      case 'p': print_athletes(); break;
      case 'q': return 0;
      default:  printf("Illegal code\n");
    }
    printf("\n");
  }
}
