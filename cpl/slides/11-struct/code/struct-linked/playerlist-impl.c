/* playerlist-impl.c: 运动员名单（结构体数组版）参考实现 */
#include <stdio.h>
#include <string.h>

#define NAME_LEN 25
#define NATION_LEN 15
#define MAX_PLAYERS 100

struct player {
  char name[NAME_LEN + 1];
  int age;
  char gender;
  char sport;
  char nation[NATION_LEN + 1];
  int score;
};

struct player players[MAX_PLAYERS];
int num_players = 0;

int find_player(const char *name)
{
  for (int i = 0; i < num_players; i++) {
    if (strcmp(players[i].name, name) == 0)
      return i;
  }
  return -1;
}

void add_player(void)
{
  char name[NAME_LEN + 1];
  char nation[NATION_LEN + 1];
  int age, score;
  char gender, sport;

  printf("Enter player name: ");
  scanf(" %25[^\n]", name);

  if (find_player(name) != -1) {
    printf("Player already exists.\n");
    return;
  }
  if (num_players == MAX_PLAYERS) {
    printf("Player list is full.\n");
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

  strcpy(players[num_players].name, name);
  players[num_players].age = age;
  players[num_players].gender = gender;
  players[num_players].sport = sport;
  strcpy(players[num_players].nation, nation);
  players[num_players].score = score;
  num_players++;
}

void search_player(void)
{
  char name[NAME_LEN + 1];
  printf("Enter player name: ");
  scanf(" %25[^\n]", name);

  int i = find_player(name);
  if (i == -1) {
    printf("Player not found.\n");
    return;
  }

  printf("Name: %s\n", players[i].name);
  printf("Age: %d\n", players[i].age);
  printf("Gender: %c\n", players[i].gender);
  printf("Sport: %c\n", players[i].sport);
  printf("Nation: %s\n", players[i].nation);
  printf("Score: %d\n", players[i].score);
}

void update_score(void)
{
  char name[NAME_LEN + 1];
  int delta;

  printf("Enter player name: ");
  scanf(" %25[^\n]", name);

  int i = find_player(name);
  if (i == -1) {
    printf("Player not found.\n");
    return;
  }

  printf("Enter score delta: ");
  scanf("%d", &delta);
  players[i].score += delta;
}

void print_players(void)
{
  printf("Name       Age Gender Sport Nation   Score\n");
  for (int i = 0; i < num_players; i++) {
    printf("%-10s %-3d %-6c %-5c %-8s %d\n",
           players[i].name,
           players[i].age,
           players[i].gender,
           players[i].sport,
           players[i].nation,
           players[i].score);
  }
}

int main(void)
{
  char code;

  for (;;) {
    printf("Enter operation code: ");
    scanf(" %c", &code);
    switch (code) {
      case 'a': add_player(); break;
      case 's': search_player(); break;
      case 'u': update_score(); break;
      case 'p': print_players(); break;
      case 'q': return 0;
      default:  printf("Illegal code\n");
    }
    printf("\n");
  }
}
