# Football League Manager: Class Diagram and Requirements

Dec 30, 2026 · @Osama

This document explains the [class diagram](https://claude.ai/artifact/N3dz77NsWfHo5Wi8DEJfnY) and shows how it covers each of the 37 Must requirements in the [requirements document](https://claude.ai/artifact/NpxMcFmFPmA428xD1metjD). Nice requirements are not covered yet.

## The classes

| Class | Responsibility |
| --- | --- |
| `ConsoleMenu` | Shows the menus, reads input and displays errors. It holds no league logic. |
| `LeagueSystem` | Holds the users and the league. Handles sign-up, approval, login and creating the league. |
| `User` | An account with an ID, a name, a role and a status. |
| `Referee` | A referee in the league, linked to a user account. Can be assigned to matches. |
| `League` | Holds the settings, venues, teams, approved referees, schedule and standings. |
| `Scheduler` | Builds the schedule and assigns the referees. |
| `Team` | A named team with a manager and its players. |
| `Player` | A player’s ID, name, shirt number and position. |
| `Venue` | A place to play, with its available days and hours. |
| `Match` | One game between two teams, with its date, time, venue, referee and score. |
| `Standing` | One team’s row in the league table. |
| Date, Time | Small helper classes for a calendar date and a time of day. |

The diagram also has three enumerations: `Role` (organizer, team manager, referee), `UserStatus` (pending, approved, rejected) and `Weekday` (Saturday to Friday), used for a venue’s available days.

Constructors and simple getters for single values are left out of the diagram. An operation that has to reject its input throws an error with a message and changes nothing, and `ConsoleMenu` shows the message.

## What each role can do

| Role | Can do | Methods |
| --- | --- | --- |
| Organizer | Create the league and change its settings | `createLeague()`, `updateSettings()` |
| Organizer | Add venues | `addVenue()` |
| Organizer | Approve or reject accounts | `approveUser()`, `rejectUser()` |
| Organizer | View the approved referees | `getReferees()` |
| Organizer | Generate the schedule | `generateSchedule()` |
| Organizer | Record and edit results | `recordResult()`, `editResult()` |
| Team manager | Register a team | `registerTeam()` |
| Team manager | Add, view and remove players | `addPlayer()`, `getPlayers()`, `removePlayer()` |
| Referee | View their own matches | `getMatches()` |

The class that holds the data does the work, so most of these methods are in `LeagueSystem`, `League` and `Team`. After login, `ConsoleMenu` checks the user’s `role` to decide which options to show. Every login is a `User`. A `Team` links to its manager’s account, and a `Referee` links to the referee’s account.

Every logged-in user can also view the full schedule and standings.

## How each requirement is covered

### League setup

| Code | What it’s for | How the diagram addresses it |
| --- | --- | --- |
| FR-1 | Create a league with a name | `LeagueSystem.createLeague()`, `League.name` |
| FR-1a | Start date entered, end date calculated | `League.startDate`; there is no end date field, only `getEndDate()` |
| FR-1b | Match timing, rest days and squad limits are settings | Five `League` fields with default values, changed with `updateSettings()` |
| FR-2 | No schedule with fewer than 2 teams | `Scheduler.checkReady()` |
| FR-3 | Add venues with name and location | `League.addVenue()`, `Venue` |
| FR-3a | Venue days and hours | `Venue.availableDays`, `opensAt`, `closesAt` |

A new league needs only a name and a start date. It starts with these defaults, which the organizer can change with `updateSettings()`:

| Setting | Default | Why |
| --- | --- | --- |
| `matchMinutes` | 15 | Short games suit a small local tournament ([example rules](https://uqsport.com.au/8075-5-a-side-football-tournament-rules-site-map)) |
| `breakMinutes` | 5 | Same example rules |
| `minRestDays` | 2 | Default set by FR-18 |
| `minPlayers` | 5 | Five players on the field, including the goalkeeper |
| `maxPlayers` | 8 | Five players and three substitutes ([FA 5-a-side law](https://www.thefa.com/football-rules-governance/lawsandrules/laws/football-5-5/law-3---the-number-of-players)) |

### Teams and players

| Code | What it’s for | How the diagram addresses it |
| --- | --- | --- |
| FR-4 | Manager registers a team with a unique name | `League.registerTeam()`, and the `manager` link from `Team` to `User` |
| FR-5 | Reject a duplicate team name | `League.registerTeam()` checks the league’s teams |
| FR-6 | Add a player with name, number and position | `League.addPlayer()`, `Player` fields |
| FR-6a | Unique player ID, one team per player | `Player.id`; `League.addPlayer()` checks every team |
| FR-7 | Shirt number is 1 to 99 and unique in the team | `Team.addPlayer()` checks both |
| FR-8 | Maximum squad size | `League.addPlayer()` checks `maxPlayers` (FR-1b replaces the fixed 25) |
| FR-9 | Minimum squad size before scheduling | `Scheduler.checkReady()` checks `minPlayers` (FR-1b replaces the fixed 11) |
| FR-10 | View and remove players | `Team.getPlayers()`, `removePlayer()` |

### Referees

| Code | What it’s for | How the diagram addresses it |
| --- | --- | --- |
| FR-12 | View the approved referees (name and ID) | `League.getReferees()`; the name and ID come from the linked `User`. `approveUser()` adds each approved referee with `League.addReferee()`, and `createLeague()` adds any approved earlier |
| FR-12a (Must part) | Referees are available whenever a venue is | `Referee` has no availability fields, so only existing matches can block one |
| FR-13a | Assign referees automatically, fewest matches first | `Scheduler.assignReferees()`; the optional manual swap is left out |
| FR-14 | Reject a double-booked referee | `Referee.assignTo()` uses `isFree()` |
| FR-15 | Referee views their own matches | `Referee.getMatches()` |

### Scheduling

| Code | What it’s for | How the diagram addresses it |
| --- | --- | --- |
| FR-16 | Every team plays every other team once | `Scheduler.generate()`; each `Match` links to 2 teams |
| FR-17 | One match per team per day | `Scheduler.canPlay()` |
| FR-18 | Minimum rest between matches, default 2 days | `Scheduler.canPlay()` with `League.minRestDays = 2` |
| FR-19 | Date, slot and venue for each match, no venue clash | `Match.date`, `startTime`, `endTime` and its 1 `Venue`; `placeMatches()` avoids clashes |
| FR-19a | Slots come from venue hours and timing, earliest first | `Venue.getSlots()`, used by `placeMatches()` |
| FR-19b | Never more matches at once than referees | `placeMatches()` compares with the number of referees from `League.getReferees()` |
| FR-19c | Refuse when no usable slots exist | `Scheduler.checkReady()` |
| FR-19d | Show the calculated end date | `League.getEndDate()` |
| FR-20 | Show the schedule, filter by team or round | `League.getSchedule()`, `getMatchesByTeam()`, `getMatchesByRound()` |

### Results and standings

| Code | What it’s for | How the diagram addresses it |
| --- | --- | --- |
| FR-23 | Record a final score | `League.recordResult()`, `Match.setResult()` |
| FR-24 | Reject negative scores and unknown matches | `setResult()` checks scores; `recordResult()` looks up `matchId` |
| FR-25 | No second result unless edited explicitly | `Match.hasResult()` blocks it; `League.editResult()` is separate |
| FR-26 | Update standings after each result (3/1/0) | `League.updateStandings()` runs after each record or edit; `Standing.getPoints()` |
| FR-27 | Sort by points, goal difference, goals scored | `League.getStandings()` returns them sorted |
| FR-28 | Show the full standings table | `Standing` fields plus `getGoalDifference()` and `getPoints()` |

### Console and accounts

| Code | What it’s for | How the diagram addresses it |
| --- | --- | --- |
| FR-31 | Numbered menu that returns to the main menu | `ConsoleMenu.run()`, `showMainMenu()`, one menu method per role, `readNumber()` |
| FR-32 | Validate input and show clear errors | `readNumber()`, `readText()`, `showError()`, plus the checks inside each class |
| FR-34a | Sign-up, organizer approval, login | `signUp()`, `approveUser()`, `rejectUser()`, `login()`, `User.status`; the `1..*` users include the built-in organizer |

## Design choices to confirm

- **Squad minimum:** a team can register first and add players later. The minimum is checked when the schedule is generated.
- **Venue hours:** each venue has one time range for all its open days. Different hours per day would need an extra class.
- **Role menus (FR-34):** `showMainMenu()` offers sign-up, login and exit. After login, `ConsoleMenu` opens the menu for the user’s role. The requirements document marks FR-34 as Nice, but the diagram includes these menus because accounts already have roles (FR-34a).
