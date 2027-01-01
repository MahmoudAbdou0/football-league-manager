# Football League Manager

A C++ console application that helps organizers run a local football league: registering teams and players, generating a clash-free match schedule, assigning referees, recording results, and keeping the standings up to date.

This is our SDLC course project (Phase 1: Analysis and Design, Phase 2: Implementation and Testing).

## Team 2

| # | Name | Role | GitHub |
|---|------|------|--------|
| 1 | _Mahmoud Abdou_ |  | @username |
| 2 | _Habiba Sabry_ |  | @username |
| 3 | _Ahmed Lotfy_ |  | @username |
| 4 | _Osama Elsonbaty_ | | @username |
| 5 | _Aml Essam_ | | @username |
| 6 | _Youssef Wael_ | | @username |

Every member also owns tasks on the Jira board.

## The problem

Local leagues and school tournaments usually schedule matches by hand. This causes clashes: a team plays twice in one day, there is no rest between matches, or a referee is booked for two matches at the same time.

## Target users

- **League organizers**: create the league, generate the schedule, view standings.
- **Team managers**: register their team and players.
- **Referees**: are assigned to matches.

## Main features

1. Register a team and its players (with validation).
2. Generate the match schedule automatically (no clashes, rest days respected).
3. Assign a referee to a match (no double-booking).
4. Record a match result and update the standings.

## Project structure

```
football-league-manager/
├── README.md
├── .gitignore
├── docs/
│   ├── requirements.md        # idea, functional and non-functional requirements
│   ├── uml/                   # use case, class, activity (x4), sequence (x2)
│   ├── menu-layout.md         # console menu screens for each role
│   ├── code-details.md        # rules for all classes and agreed behavior
│   └── test-cases.md          # 10 test case designs
├── src/
│   ├── main.cpp
│   ├── models/                # User, Team, Player, Match, Referee, Venue, League, Standing, Date, Time
│   ├── services/              # LeagueSystem (accounts and the league), Scheduler
│   └── ui/                    # console menus
└── tests/
```

## How to build and run

Requires a C++17 compiler (g++ / MinGW / Code::Blocks).

```bash
g++ -std=c++17 src/main.cpp src/models/*.cpp src/services/*.cpp src/ui/*.cpp -o league
./league        # on Windows: league.exe
```

## Documents

| Deliverable | Location |
|---|---|
| Requirements | `docs/requirements.md` |
| UML diagrams | `docs/uml/` |
| Console menu layout | `docs/menu-layout.md` |
| Code rules and agreed behavior | `docs/code-details.md` |
| Test cases | `docs/test-cases.md` |
| Jira board | _add link_ |

## Team workflow

- **Agile board:** Jira (project key `FLM`). Every task has an owner and a status: To Do / In Progress / Done.
- **Branches:** one branch per feature, named `feature/FLM-<number>-<short-name>` (for example `feature/FLM-12-schedule-generator`).
- **Commits:** clear messages starting with the issue key and a type, for example `FLM-12 feat: generate round-robin schedule`. Types: `feat`, `fix`, `docs`, `test`, `refactor`.
- **Pull requests:** when a feature is done, open a PR from its branch, get at least one teammate to review it, then merge into `main`. Never push directly to `main`.
- The code must always match the Class Diagram in `docs/uml/`.
