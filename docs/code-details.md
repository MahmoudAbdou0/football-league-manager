# Football League Manager: Code Details

Jan 1, 2027

The [class diagram](uml/class-diagram/class-diagram.png) shows the classes, and the header files in `src/` list every method with the checks it must do. This document adds the rules that apply to all classes and the behavior the requirements don't settle.

If you need a public method or a class that isn't in the headers, agree on it first and add it to the class diagram in the same pull request.

## Rules for all classes

- **Attributes are private.** Other classes read them through getters.
- **Lines in the diagram are attributes in the code.** For example, the line from `League` to `Team` is the private `teams` list in `League`.
- **Owned objects** (filled diamond) are stored as normal pointers, such as `std::vector<Team*> teams`. The class that owns them deletes them in its destructor, and can't be copied. The one league in `LeagueSystem` is a `League*`, which is `nullptr` until the league is created.
- **Linked objects** (plain line or arrow) are also stored as normal pointers, such as `User* manager`. They are never deleted by the class that holds the link.
- **List getters** return a list of pointers. Changing that list does not change the original. Standings are the exception: they are plain objects, stored and returned as `std::vector<Standing>`.
- **Handing over objects:** `addVenue()` and `addPlayer()` take over the object they are given, and `Scheduler.generate()` hands its new matches to `League`. If `addVenue()` or `addPlayer()` throws, it has not taken the object, so the caller deletes it. If `generate()` throws, it first deletes the matches it created.
- **Rejected operations** throw `std::invalid_argument` or `std::runtime_error` with a clear message, and change nothing. `ConsoleMenu` catches the error and shows it.

## Who owns what

| Class | Owned (deleted in the destructor) | Linked (never deleted) |
| --- | --- | --- |
| `ConsoleMenu` | | `system`, `currentUser` |
| `LeagueSystem` | `users`, `league` | |
| `League` | `referees`, `venues`, `teams`, `schedule` | |
| `Team` | `players` | `manager` |
| `Referee` | | `account`, `matches` |
| `Match` | | `teamA`, `teamB`, `venue`, `referee` |
| `Standing` | | `team` |

## How the classes work together

- **Adding a player:** `ConsoleMenu` always calls `League.addPlayer()`, never `Team.addPlayer()` directly.
  1. `League.addPlayer()` checks that the squad is below `maxPlayers` and that the player ID isn't already used in any team.
  2. It then calls `Team.addPlayer()`, which checks that the shirt number is from 1 to 99 and not already used in that team, and adds the player.
- **Assigning a referee:** `Referee.assignTo(match)` adds the match to the referee's list and also calls `match.setReferee()`, so both sides always agree.
- **Generating the schedule:** `League.generateSchedule()` creates a `Scheduler` when it needs it. `Scheduler.generate()` calls `checkReady()`, `placeMatches()`, then `assignReferees()`. A new match has no ID: once all matches are placed, `placeMatches()` sorts them by date, time and venue, and numbers them with `Match.setId()`.

## Agreed behavior

The requirements don't settle these points. These answers are agreed, so code them as written.

| Question | Answer |
| --- | --- |
| How are rest days counted? | As full free days: with 2 rest days, a team that plays on Monday can play again on Thursday. |
| Can the schedule be generated twice? | No. In this version it is generated once, and `generateSchedule()` refuses if a schedule already exists. |
| Can teams, players, venues or settings change after the schedule is generated? | Teams, venues and settings: no. Players: yes. The maximum always applies, and the minimum is checked only when the schedule is generated. |
| Can a venue stay open past midnight? | No. The closing time must be later than the opening time on the same day. |
| Who chooses the IDs? | Users type their own ID at sign-up, and managers type player IDs. Duplicates are rejected. Match IDs are numbered automatically from 1, in date and time order. |
| Is a player's position free text? | Yes, but it can't be empty. |
| What do the standings show before any result? | Every team, with zeros. The standings are also updated when a team registers. |
| How does the organizer log in the first time? | With a fixed ID, `admin`, created at startup. |
| Can team managers and referees see the full schedule and standings? | Yes, every logged-in user can view both. |
