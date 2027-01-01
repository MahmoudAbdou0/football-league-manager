# Football League Manager: Requirements Document

Dec 24, 2026

SDLC Course Project · Phase 1: Analysis and Design

## 1. Introduction

### 1.1 Purpose

This document describes what the Football League Manager system must do (functional requirements) and how well it must do it (non-functional requirements). It is the base for the UML diagrams, the C++ implementation, and the test cases.

### 1.2 Project description

Football League Manager is a C++ console application that helps organize a local football league. Team managers and referees sign up, the organizer approves their accounts, team managers register teams and players, the system generates a match schedule without clashes, and after each match the organizer records the result and the system updates the standings table.

### 1.3 Problem statement

Local leagues and school tournaments usually build the schedule by hand. This causes clashes: a team plays twice on the same day, a team gets no rest between matches, or a referee is booked for two matches at the same time. Results and standings are also calculated by hand, which leads to mistakes.

### 1.4 Target users (actors)

- **League Organizer (Admin):** creates the league, generates the schedule, assigns referees, records results, and views standings. This is the main actor.
- **Team Manager:** registers a team and manages its players.
- **Referee:** is assigned to matches and can view their own assigned matches.

### 1.5 Scope

**In scope:** league setup, team and player registration, automatic scheduling, referee assignment, result recording, standings, and a console menu.

**Out of scope:** a graphical interface, a database, real-time live scores, online access, and payments.

### 1.6 Definitions

- **Fixture / Match:** one game between two teams on a date and time, at a venue, with a referee.
- **Round-robin:** a schedule in which every team plays every other team once.
- **Standing:** a team’s row in the league table (played, won, drawn, lost, goals for, goals against, goal difference, points).

## 2. Functional Requirements

Priority: **Must** = required for the system to work. **Nice** = optional, only if time allows.

### 2.1 League management

- **FR-1 (Must):** The system shall let the organizer create a league with a name.
- **ADDED FR-1a (Must):** The organizer shall enter a start date when creating the league. There is no end date: the system calculates it from the schedule.
- **ADDED FR-1b (Must):** The organizer shall set the match timing: match length, the break between matches on the same venue, the minimum rest days between a team’s matches, and the minimum and maximum number of players per team. These are settings, not values fixed in the code. A team is accepted only if its manager has entered at least the minimum number of players, and no more than the maximum; these values replace the fixed 11 and 25 in FR-8, FR-9 and BR-7.
- **FR-2 (Must):** The system shall not generate a schedule unless the league has at least 2 registered teams.
- **FR-3 (Must):** The system shall let the organizer add venues (name and location) to be used for matches.
- **ADDED FR-3a (Must):** Each venue shall have its available days and hours, for example daily from 5 PM to 10 PM, or Friday and Saturday from 4 PM to 10 PM. The scheduler uses only these times.

### 2.2 Team and player management

- **FR-4 (Must):** The system shall let a team manager register a team with a unique name.
- **FR-5 (Must):** The system shall reject a team whose name already exists in the league.
- **FR-6 (Must):** The system shall let a team manager add a player to a team with a name, a shirt number, and a position.
- **ADDED FR-6a (Must):** Each player shall have a unique player ID. The system shall reject a player who is already registered in another team of the same league.
- **FR-7 (Must):** The system shall reject a player whose shirt number is already used in the same team or is outside the range 1 to 99.
- **FR-8 (Must):** The system shall limit a team to the league's maximum number of player (default 8).
- **FR-9 (Must):** The system shall require a team to have at least the league's minimum number of players (default 5) players before the schedule is generated.
- **FR-10 (Must):** The system shall let the manager view and remove players from a team.
- **FR-11 (Nice):** The system shall let the user search for a player or a team by name.

### 2.3 Referee management

- **FR-12 (Must):** The system shall let the organizer view the list of approved referees (name and ID).
- **ADDED FR-12a (Must and Nice):** Must: every registered referee is assumed to be available whenever a venue is available. Nice: referees can enter their general availability, for example daily from 4 PM to 10 PM, and dates they are not available; if entered, these are always respected.
- **FR-13 (Nice):** The system shall let the organizer assign a referee to a match.
- **ADDED FR-13a (Must):** After generating the schedule, the system shall assign an available referee to every match automatically, preferring the referee with the fewest matches so far. optional: The organizer can then swap a referee by hand (FR-13), with the check in FR-14. If the team keeps assignment by hand only, the system shall at least list the referees who are free and available for the selected match.
- **FR-14 (Must):** The system shall reject an assignment if the referee is already assigned to another match at the same date and time.
- **FR-15 (Must):** The system shall let a referee view the list of matches assigned to them.

### 2.4 Scheduling

- **FR-16 (Must):** The system shall generate a single round-robin schedule in which every team plays every other team once.
- **FR-17 (Must):** The system shall make sure no team plays more than one match on the same day.
- **FR-18 (Must):** The system shall respect a minimum rest period between two matches of the same team (default: 2 days).
- **FR-19 (Must):** The system shall assign a date, a time slot, and a venue to every match, and shall not use the same venue at the same date and time for two matches.
- **ADDED FR-19a (Must):** Time slots shall come from the venue hours (FR-3a) and the match timing (FR-1b). The scheduler places each match in the earliest valid slot from the start date onward.
- **ADDED FR-19b (Must):** The scheduler shall never place more matches at the same time than there are available referees, so every match can get a referee (BR-1).
- **ADDED FR-19c (Must):** The system shall refuse to generate a schedule, with a clear message, when no usable slots exist, for example when there are no venues or no venue has available hours.
- **ADDED FR-19d (Must):** After generating, the system shall show the calculated end date: the date of the last match.
- **FR-20 (Must):** The system shall show the full schedule, with the option to filter by team or by round.
- **FR-21 (Nice):** The system shall support a double round-robin (home and away).
- **FR-22 (Nice):** The system shall let the organizer postpone or reschedule a match without breaking the rules above.

### 2.5 Results and standings

- **FR-23 (Must):** The system shall let the organizer record the final score of a scheduled match.
- **FR-24 (Must):** The system shall reject negative scores and shall reject a result for a match that is not in the schedule.
- **FR-25 (Must):** The system shall not allow a result to be recorded twice for the same match, unless it is edited explicitly.
- **FR-26 (Must):** The system shall update the standings automatically after each result: a win gives 3 points, a draw gives 1, and a loss gives 0.
- **FR-27 (Must):** The system shall sort the standings by points, then goal difference, then goals scored.
- **FR-28 (Must):** The system shall display the standings table showing played, won, drawn, lost, goals for, goals against, goal difference, and points.
- **FR-29 (Nice):** The system shall show a top scorers list, which requires recording the scorers of each goal.
- **FR-30 (Nice):** The system shall record yellow and red cards.

### 2.6 Console interface and data

- **FR-31 (Must):** The system shall provide a console menu that the user can navigate by entering numbers, and shall return to the main menu after each action.
- **FR-32 (Must):** The system shall validate every input and show a clear error message instead of failing.
- **FR-33 (Nice):** The system shall save all data to a file on exit and load it when it starts.
- **FR-34 (Nice):** The system shall ask the user to select a role (Organizer, Team Manager, Referee) at the start and show only the options for that role.
- **ADDED FR-34a (Must):** Anyone can sign up for a Team Manager or Referee account. The organizer approves or rejects each account, and an account can’t log in until it is approved. The organizer account exists from the start. Signing up is the only way for a referee to join. Once approved, they are added to the referee list (FR-12).

## 3. Non-Functional Requirements

### 3.1 Usability

- **NFR-1:** The console menu shall be simple: numbered options, a clear title for each screen, and a way to go back.
- **NFR-2:** Error messages shall say what went wrong and what the user should enter instead.
- **NFR-3:** Tables (schedule and standings) shall be aligned and readable in an 80-column console.

### 3.2 Reliability and robustness

- **NFR-4:** The system shall not crash on invalid input, such as letters instead of numbers or empty text.
- **NFR-5:** The system shall keep its data consistent: a rejected action must not change any data.

### 3.3 Performance

- **NFR-6:** The system shall generate a schedule for up to 20 teams in under 2 seconds.
- **NFR-7:** Every menu action shall respond in under 1 second.

### 3.4 Maintainability

- **NFR-8:** The code shall match the Class Diagram: each class in the diagram exists in the code with the same name and responsibilities.
- **NFR-9:** Each class shall be in its own header and source file, and the code shall follow one naming style.
- **NFR-10:** Scheduling, standings, and validation logic shall be separate from the console interface code.

### 3.5 Portability

- **NFR-11:** The system shall compile with a standard C++17 compiler and run on Windows and Linux without changes.

### 3.6 Testability

- **NFR-12:** Every Must requirement shall be verifiable by a test case, and the 10 test cases shall include both positive and negative scenarios.

### 3.7 Security (basic)

- **NFR-13:** The system shall validate all user input before using it. Passwords are not required in this version.

## 4. Business Rules

- **BR-1:** A match has exactly two different teams, one venue, one date and time, and one referee.
- **BR-2:** A team cannot play against itself.
- **BR-3:** A win gives 3 points, a draw gives 1, and a loss gives 0.
- **BR-4:** Standings are sorted by points, then goal difference, then goals scored.
- **BR-5:** A referee cannot be assigned to two matches at the same date and time.
- **ADDED BR-5a:** A referee is available whenever a venue is available. If referees enter their availability (FR-12a, Nice), they are assigned only within it.
- **BR-6:** A shirt number is unique inside a team.
- **ADDED BR-6a:** A player belongs to only one team in the league.
- **BR-7:** A team has between 11 and 25 players.

## 5. Assumptions and Constraints

- The system is a **C++ console application** with a simple text UI.
- Data is kept in memory during a run. Saving to a file is optional (FR-33).
- The default values (rest days, squad size, points) can be changed in one place in the code.
- **ADDED:** Rest days and match timing are league settings entered by the organizer (FR-1b), not only values in the code.
- **ADDED:** The app runs on one computer. All users use that machine. Remote access for team managers, referees and guests is future work.
- The team has **6 members** and about **4 weeks** to deliver Phase 1 and Phase 2.
- The work follows **Agile** with a Jira board, and **Git** with one branch per feature and a Pull Request for each.

## 6. Traceability: Main Use Cases

These use cases come from the Must requirements and are good candidates for the diagrams.

- **Generate match schedule:** FR-16 to FR-20.
- **Record match result and update standings:** FR-23 to FR-28.
- **Register a team and its players:** FR-4 to FR-10.
- **Assign a referee to a match:** FR-12 to FR-15.
- **ADDED:** Generate match schedule also covers FR-1a, FR-1b, FR-3a and FR-19a to FR-19d. Assign a referee also covers FR-12a and FR-13a.
