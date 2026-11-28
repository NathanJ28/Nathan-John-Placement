# Team Manager

A modern C++ object-oriented tournament management and scoreboard application. It supports team registrations, match results tracking, pluggable scoring rules (e.g. Win/Loss), and sorted league standings.

## Features
- Has two different tabs one which is for managing teams and the other for which is seeing the placements and ranking of the teams.
- **Object-Oriented Design:** Clear separation of concerns between Team managing and viewing the results of each team
- **Strategy Pattern for Scoring:** Has a win/loss ratio which determines the placements for each team
- Win/Loss Ratio: Wins divided by losses.
- **Sorted Standings:** Standings are automatically ranked in order of best team to worst team when viewing the standings tab.
- **Validation:** Enforces non-empty team names, unique registrations, and valid non-negative match scores between registered teams.

## Project Structure
```text
tournament-scoreboard/
├── README.md
├── include/
│   └── Tournament.h     # Header file defining Team, Match, ScoringRule, Tournament
└── src/
    ├── Tournament.cpp   # Implementation file
    └── main.cpp         # Driver program
```

## Building and Running
- Teams Tab: You start at the team management tab. This tab has a Add team, delete team, save team, load team, and an exit function. You are allowed to add any team that you want to add (any team name is allowed). You can add a team by clicking on the blank area at the top and writing in a team name and it will automatically get all of the data for that team. The delete team function is to delete a team in case you didn't want that team or mistyped a team name. You delete a team by clicking on a team with the mouse and pressing the delete team button. Next is the save and load button. You can click on a team and press the save button to make sure that the team is saved just in case you manage to accidentally delete this team you could bring the team back by loading the team if you saved them before you deleted that team. you do this by pressing load team and the last team you saved and deleted afterwards will end up coming back. The exit function just exits the program after it is pressed so if you want to leave you can just press the exit button.

- Standings Tab: The standings tab is a tab that will show the results of each of the teams that you entered. These results are randomly generated numbers between 0-100 for the wins so it is completely random what team will end up winning. It is 100 games that each team ends up playing and whatever team has the highest win/loss ratio will be the winner. The teams are placed from first to last place on the standings tab. You can see the teams wins and losses. The standings tab will display the name of each team and their performance throughout the 100 games they played.
## Example Output
Teams Tab:

Add a Team:

| Team |  

| Noob |

| Pro  |

|Hacker|

Add Team(button)

Save Team (button)

Load Team (button)

Delete Team (button)

   Exit (button)

Standings Tab:

Placement | Team | W | L | W/L Ratio

|    1    | Noob |89| 11 | 8.09

|    2    | Pro  |45| 55 | .82

|    3    |Hacker|23| 77 | .30

-The top of these guis will have the two tabs teams and standings.

-Also (button) is to represent that it's supposed to be a button not that I'll actually put (button) in the GUI.
