# Football League Manager: Console Menu Layout

This document sketches the console screens for each role. It goes with the [use case diagram](uml/use-case/use-case-diagram.png) ([draw.io source](uml/use-case/use-case-diagram.drawio)) and is the base for `ConsoleMenu` in `src/ui/`.

The screens cover the Must requirements. The Nice options are listed [at the end](#nice-options), with the place each one would take. The names, dates and numbers in the sketches are sample data.

## Rules for every screen

These rules cover NFR-1 to NFR-5, FR-31 and FR-32.

1. **Title:** every screen starts with a title between two lines of `=`. Role screens also show who is logged in.
2. **Numbered options:** the user always chooses by typing a number.
3. **Way back:** `0` is always the last option. It means Back, except in the main menu (Exit) and the role menus (Log out).
4. **Forms:** a form asks for one value at a time, then shows `1. Save` and `0. Back without saving`. Nothing changes until the user chooses Save. `0` can be a real value in a form (a score, for example), so it does not cancel while a value is being typed.
5. **Wrong input:** the screen shows an error that says what went wrong and what to enter, then asks the same question again.
6. **Rejected on Save:** if the system refuses the data (a duplicate team name, for example), it shows the reason, changes nothing and goes back to the menu.
7. **After an action:** the system shows a message, waits for Enter and returns to the menu for the user's role.
8. **Width:** no line is longer than 80 characters.

## Navigation map

```
Main menu
|-- 1. Sign up
|-- 2. Log in
|   |-- Organizer menu
|   |   |-- 1. Approve or reject accounts
|   |   |-- 2. View approved referees
|   |   |-- 3. League setup
|   |   |   |-- 1. Create league
|   |   |   |-- 2. Change league settings
|   |   |   |-- 3. Add venue
|   |   |   `-- 0. Back
|   |   |-- 4. Generate match schedule
|   |   |-- 5. View schedule
|   |   |-- 6. Match results
|   |   |   |-- 1. Record a result
|   |   |   |-- 2. Edit a result
|   |   |   `-- 0. Back
|   |   |-- 7. View standings
|   |   `-- 0. Log out
|   |-- Team Manager menu
|   |   |-- 1. Register team
|   |   |-- 2. View players
|   |   |-- 3. Add player
|   |   |-- 4. Remove player
|   |   |-- 5. View schedule
|   |   |-- 6. View standings
|   |   `-- 0. Log out
|   `-- Referee menu
|       |-- 1. View my assigned matches
|       |-- 2. View schedule
|       |-- 3. View standings
|       `-- 0. Log out
`-- 0. Exit
```

## 1. Before login

### 1.1 Main menu

```
================================================================================
                            FOOTBALL LEAGUE MANAGER
================================================================================
 1. Sign up
 2. Log in
 0. Exit
--------------------------------------------------------------------------------
Choose an option (0-2): _
```

### 1.2 Sign up

Only Team Managers and Referees sign up. The organizer account exists from the start (FR-34a).

```
================================================================================
                                    SIGN UP
================================================================================
I am a:
 1. Team Manager
 2. Referee
 0. Back
--------------------------------------------------------------------------------
Choose an option (0-2): 2

Choose a user ID: ahmed.sami
Full name:        Ahmed Sami

 1. Save
 0. Back without saving
Choose an option (0-1): 1

Account created. You can log in after the organizer approves it.
Press Enter to continue...
```

### 1.3 Log in

There is no password in this version (NFR-13). The system opens the menu for the role of the account.

```
================================================================================
                                     LOG IN
================================================================================
 1. Enter user ID
 0. Back
--------------------------------------------------------------------------------
Choose an option (0-1): 1

User ID: ahmed.sami

[Error] This account is waiting for approval. Ask the organizer to approve it,
        then log in again.
Press Enter to continue...
```

Other messages: `No account has this ID. Check the ID or sign up first.` and `This account was rejected. Contact the organizer.`

## 2. League Organizer

### 2.1 Organizer menu

```
================================================================================
                                 ORGANIZER MENU
================================================================================
Logged in as: admin (League Organizer)

 1. Approve or reject accounts
 2. View approved referees
 3. League setup
 4. Generate match schedule
 5. View schedule
 6. Match results
 7. View standings
 0. Log out
--------------------------------------------------------------------------------
Choose an option (0-7): _
```

Options that need a league show `There is no league yet. Create one in League setup first.` until it exists.

### 2.2 Approve or reject accounts

```
================================================================================
                           APPROVE OR REJECT ACCOUNTS
================================================================================
 No  User ID         Name                  Role
 --  --------------  --------------------  ------------
  1  ahmed.sami      Ahmed Sami            Referee
  2  mona.adel       Mona Adel             Team Manager
  0. Back
--------------------------------------------------------------------------------
Choose an account (0-2): 1

Ahmed Sami (Referee)
 1. Approve
 2. Reject
 0. Back
Choose an option (0-2): 1

Ahmed Sami is approved and is now in the referee list.
Press Enter to continue...
```

### 2.3 View approved referees

```
================================================================================
                               APPROVED REFEREES
================================================================================
 ID              Name
 --------------  --------------------
 ahmed.sami      Ahmed Sami
 omar.adel       Omar Adel

 0. Back
--------------------------------------------------------------------------------
Choose an option (0): _
```

### 2.4 League setup

```
================================================================================
                                  LEAGUE SETUP
================================================================================
League: (none)

 1. Create league
 2. Change league settings
 3. Add venue
 0. Back
--------------------------------------------------------------------------------
Choose an option (0-3): _
```

### 2.5 Create league

The end date is not asked for. The system calculates it from the schedule (FR-1a).

```
================================================================================
                                 CREATE LEAGUE
================================================================================
League name:             Summer Cup
Start date (YYYY-MM-DD): 15/01/2027

[Error] "15/01/2027" is not a valid date. Enter it as YYYY-MM-DD, for example
        2027-01-15.
Start date (YYYY-MM-DD): 2027-01-15

 1. Save
 0. Back without saving
Choose an option (0-1): _
```

### 2.6 Change league settings

The user changes one setting at a time. The values shown are the defaults in the [class diagram document](class-diagram-requirements.md).

```
================================================================================
                             CHANGE LEAGUE SETTINGS
================================================================================
 1. Match length (minutes)                         15
 2. Break between matches on a venue (minutes)      5
 3. Minimum rest days between a team's matches      2
 4. Minimum players per team                        5
 5. Maximum players per team                        8
 0. Back
--------------------------------------------------------------------------------
Choose a setting to change (0-5): 3

Minimum rest days (now 2, enter 0 or more): 3

 1. Save
 0. Back without saving
Choose an option (0-1): _
```

### 2.7 Add venue

```
================================================================================
                                   ADD VENUE
================================================================================
Venue name: City Park
Location:   Nasr City

Available days:
 1. Saturday   2. Sunday   3. Monday   4. Tuesday   5. Wednesday
 6. Thursday   7. Friday   8. Every day
Enter one or more numbers with spaces between them: 8

Opens at (HH:MM):  17:00
Closes at (HH:MM): 22:00

 1. Save
 0. Back without saving
Choose an option (0-1): _
```

### 2.8 Generate match schedule

The schedule can be generated only once, so the system asks for confirmation. It then checks everything and lists all the problems together. Referees are assigned automatically after the matches are placed (FR-13a).

```
================================================================================
                            GENERATE MATCH SCHEDULE
================================================================================
League: Summer Cup     Teams: 4     Venues: 1     Referees: 2

 1. Generate
 0. Back
--------------------------------------------------------------------------------
Choose an option (0-1): 1

Generate the schedule? You can't undo this or generate it again. Teams, venues
and settings can't be changed afterwards.
 1. Generate
 0. Back without generating
Choose an option (0-1): 1

Schedule generated: 6 matches in 3 rounds. Every match has a referee.
Last match: 2027-01-21
Press Enter to continue...
```

If something is missing:

```
[Error] Cannot generate the schedule:
 - Team "Red Eagles" has 3 players. Add at least 2 more (the minimum is 5).
 - No venue has available hours. Add a venue in League setup.
 - No referees are approved. Approve at least one referee.
Press Enter to continue...
```

Nothing is saved in this case, so the organizer can fix the problems and try again.

If the schedule already exists, this message is shown instead of the options above:

```
[Error] The schedule has already been generated, and it can be generated only
        once. Choose "View schedule" to see it.
Press Enter to continue...
```

### 2.9 Match results

```
================================================================================
                                 MATCH RESULTS
================================================================================
 1. Record a result
 2. Edit a result
 0. Back
--------------------------------------------------------------------------------
Choose an option (0-2): _
```

### 2.10 Record a result

Edit a result looks the same, but it accepts only matches that already have a result and shows the old score first. The standings are updated after each save (FR-26).

```
================================================================================
                                RECORD A RESULT
================================================================================
Match number from the schedule (0 = Back): 1

Round 1, 2027-01-15 17:00: Nile Lions vs Delta Stars
Goals for Nile Lions:  -2

[Error] Goals cannot be negative. Enter 0 or more.
Goals for Nile Lions:  2
Goals for Delta Stars: 1

 1. Save
 0. Back without saving
Choose an option (0-1): 1

Result saved: Nile Lions 2 - 1 Delta Stars. The standings are updated.
Press Enter to continue...
```

Other messages: `There is no match with this number. Check the number in the schedule.` and `This match already has a result. Use "Edit a result" to change it.`

## 3. Team Manager

### 3.1 Team Manager menu

```
================================================================================
                               TEAM MANAGER MENU
================================================================================
Logged in as: Mona Adel (Team Manager)

 1. Register team
 2. View players
 3. Add player
 4. Remove player
 5. View schedule
 6. View standings
 0. Log out
--------------------------------------------------------------------------------
Choose an option (0-6): _
```

The player options work only on the manager's own teams. A manager with more than one team chooses the team first, from a numbered list with `0. Back`. A manager with no team sees `You have no team yet. Choose "Register team" first.`

### 3.2 Register team

```
================================================================================
                                 REGISTER TEAM
================================================================================
Team name: Nile Lions

 1. Save
 0. Back without saving
Choose an option (0-1): 1

[Error] A team named "Nile Lions" already exists. Choose another name.
Press Enter to continue...
```

### 3.3 View players

```
================================================================================
                              PLAYERS: RED EAGLES
================================================================================
 Shirt  Player ID   Name                  Position
 -----  ----------  --------------------  ------------
     1  P101        Karim Hassan          Goalkeeper
     9  P102        Ali Mostafa           Forward

Players: 2 (minimum 5, maximum 8)

 0. Back
--------------------------------------------------------------------------------
Choose an option (0): _
```

### 3.4 Add player

```
================================================================================
                             ADD PLAYER: RED EAGLES
================================================================================
Player ID:           P103
Name:                Samir Fathy
Shirt number (1-99): 120

[Error] Shirt number must be from 1 to 99. Enter another number.
Shirt number (1-99): 10
Position:            Midfielder

 1. Save
 0. Back without saving
Choose an option (0-1): _
```

Messages on Save: `Shirt number 10 is already used in this team. Choose another number.`, `Player P103 is already registered in another team. Check the player ID.` and `This team already has 8 players, which is the maximum. Remove a player first.`

### 3.5 Remove player

```
================================================================================
                           REMOVE PLAYER: RED EAGLES
================================================================================
 1. P101  Karim Hassan (shirt 1)
 2. P102  Ali Mostafa (shirt 9)
 0. Back
--------------------------------------------------------------------------------
Choose a player (0-2): 2

Remove Ali Mostafa from Red Eagles?
 1. Remove
 0. Back without removing
Choose an option (0-1): _
```

## 4. Referee

### 4.1 Referee menu

```
================================================================================
                                  REFEREE MENU
================================================================================
Logged in as: Ahmed Sami (Referee)

 1. View my assigned matches
 2. View schedule
 3. View standings
 0. Log out
--------------------------------------------------------------------------------
Choose an option (0-3): _
```

### 4.2 View my assigned matches

```
================================================================================
                              MY ASSIGNED MATCHES
================================================================================
 No  Rd  Date        Time   Home          Away          Venue
 --  --  ----------  -----  ------------  ------------  ----------
  1   1  2027-01-15  17:00  Nile Lions    Delta Stars   City Park
  3   2  2027-01-18  17:00  Nile Lions    Red Eagles    City Park
  5   3  2027-01-21  17:00  Nile Lions    Cairo Blues   City Park

 0. Back
--------------------------------------------------------------------------------
Choose an option (0): _
```

If there are none: `You have no assigned matches yet.`

## 5. Screens shared by all roles

### 5.1 View schedule

The table follows section 6 of [scheduling-decisions.md](scheduling-decisions.md).

```
================================================================================
                                    SCHEDULE
================================================================================
 1. All matches
 2. One team
 3. One round
 0. Back
--------------------------------------------------------------------------------
Choose an option (0-3): 1

No   Rd  Date        Time   Home          Away          Venue       Referee
---  --  ----------  -----  ------------  ------------  ----------  ----------
  1   1  2027-01-15  17:00  Nile Lions    Delta Stars   City Park   Ahmed Sami
  2   1  2027-01-15  17:20  Red Eagles    Cairo Blues   City Park   Omar Adel
  3   2  2027-01-18  17:00  Nile Lions    Red Eagles    City Park   Ahmed Sami
  4   2  2027-01-18  17:20  Delta Stars   Cairo Blues   City Park   Omar Adel
  5   3  2027-01-21  17:00  Nile Lions    Cairo Blues   City Park   Ahmed Sami
  6   3  2027-01-21  17:20  Delta Stars   Red Eagles    City Park   Omar Adel

Last match: 2027-01-21
Press Enter to continue...
```

"One team" shows a numbered list of teams, and "One round" asks for the round number. Both accept `0` for Back. Before the schedule exists, the screen shows `There is no schedule yet. The organizer has to generate it first.`

### 5.2 View standings

```
================================================================================
                                   STANDINGS
================================================================================
 Pos  Team                   P   W   D   L   GF   GA   GD  Pts
 ---  --------------------  --  --  --  --  ---  ---  ---  ---
   1  Nile Lions             1   1   0   0    2    1   +1    3
   2  Red Eagles             1   0   1   0    0    0    0    1
   3  Cairo Blues            1   0   1   0    0    0    0    1
   4  Delta Stars            1   0   0   1    1    2   -1    0

P played, W won, D drawn, L lost, GF goals for, GA goals against,
GD goal difference, Pts points

 0. Back
--------------------------------------------------------------------------------
Choose an option (0): _
```

## Nice options

These appear in a menu only if the feature is built. The use case diagram shows the ones that are separate use cases in yellow.

| Code | Option | Where it goes |
| --- | --- | --- |
| FR-11 | Search for a team or player | Every role menu |
| FR-12a | Enter my availability | Referee menu |
| FR-13 | Swap a referee | Organizer menu |
| FR-21 | Single or double round-robin | A question in Generate match schedule |
| FR-22 | Reschedule a match | Organizer menu |
| FR-29, FR-30 | Record scorers and cards | An extra step after saving a result |
| FR-29 | View top scorers | An option on the standings screen |
| FR-33 | Save and load | No menu option: it runs on exit and at the start |

## Use cases, screens and requirements

| Use case | Actor | Screen | Requirements |
| --- | --- | --- | --- |
| Sign up | Team Manager, Referee | 1.2 | FR-34a |
| Log in | All | 1.3 | FR-34, FR-34a |
| Approve or reject accounts | Organizer | 2.2 | FR-34a |
| View approved referees | Organizer | 2.3 | FR-12 |
| Create league | Organizer | 2.5 | FR-1, FR-1a |
| Change league settings | Organizer | 2.6 | FR-1b |
| Add venue | Organizer | 2.7 | FR-3, FR-3a |
| Generate match schedule | Organizer | 2.8 | FR-16 to FR-19, FR-19a, FR-19b, FR-19d |
| Check league is ready (included) | Organizer | 2.8 | FR-2, FR-9, FR-19c |
| Assign referees automatically (included) | Organizer | 2.8 | FR-12a (Must part), FR-13a, FR-14 |
| Record match result | Organizer | 2.10 | FR-23, FR-24, FR-25 |
| Edit match result | Organizer | 2.10 | FR-24, FR-25 |
| Update standings (included) | Organizer | 2.10 | FR-26 |
| Register team | Team Manager | 3.2 | FR-4, FR-5 |
| View players | Team Manager | 3.3 | FR-10 |
| Add player | Team Manager | 3.4 | FR-6, FR-6a, FR-7, FR-8 |
| Remove player | Team Manager | 3.5 | FR-10 |
| View my assigned matches | Referee | 4.2 | FR-15 |
| View schedule | All | 5.1 | FR-19d, FR-20 |
| View standings | All | 5.2 | FR-27, FR-28 |

FR-31 and FR-32 apply to every screen.
