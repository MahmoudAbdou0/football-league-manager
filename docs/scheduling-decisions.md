# Scheduling decisions

**Author:** Lotfy (Scheduling) · **Updated:** Dec 31, 2026 · **Status:** Matches the class diagram frozen on Dec 31, plus two small additions (section 7) to confirm at the review

The [class diagram](uml/class-diagram/class-diagram.png) is final. This file adds the scheduling rules it can't show, so the code and the test cases agree. The [activity diagram](uml/activity/generate-schedule-activity.png) and the [sequence diagram](uml/sequence/generate-schedule-sequence.png) draw the same flow.

## Summary

| # | Question | Decision | In the class diagram |
|---|---|---|---|
| 1 | What does "2 rest days" mean? | 2 full days with no match between two matches of a team. A team that plays on Friday plays next on Monday at the earliest. | `Scheduler.canPlay()` |
| 2 | Where do the time slots come from? | On each open day of a venue: from `opensAt`, every match length plus break, as long as the match ends by `closesAt`. | `Venue.getSlots()`, `Date`, `Time` |
| 3 | What does a match hold? | Two teams (`teamA` is home), a venue, a referee, a date, times and a score. Matches are numbered in date and time order. | `Match` |
| 4 | How do scheduling and referees connect? | Matches whose times overlap need different referees. The scheduler never overlaps more matches than there are referees, so assigning referees can't fail. | `placeMatches()`, `assignReferees()`, `Referee.isFree()` |
| 5 | What is checked before generating? | Everything, in one place. One error lists every problem. | `Scheduler.checkReady()` |
| 6 | Who prints the schedule? | `ConsoleMenu`. The scheduler never prints. | `ConsoleMenu`, `League.getSchedule()` |
| 7 | Can the organizer generate again? | Yes, until the first result is recorded. After that the schedule is locked. | Needs `League.clearSchedule()` and `Referee.clearMatches()` |

---

## 1. What "2 rest days" means

**Decision:** `minRestDays` is the number of full days with no match between two matches of the same team. With the default of 2, a team that plays on Friday can play again on Monday at the earliest.

| Last match | `minRestDays` | Earliest next match |
|---|---|---|
| Fri, Jan 15, 2027 | 0 | Sat, Jan 16 |
| Fri, Jan 15, 2027 | 2 (default) | Mon, Jan 18 |
| Fri, Jan 15, 2027 | 3 | Tue, Jan 19 |

- `canPlay(team, date, placed, minRestDays)` is false if the team has a match in `placed` whose date is `minRestDays` days or fewer away: `abs(matchDate.daysUntil(date)) <= minRestDays`.
- This also covers FR-17 (never two matches on one day), even when `minRestDays` is 0.
- The check runs against every match the team already has, before and after the date, because the scheduler may fill an earlier gap.
- Only dates count, not times.
- The schedule example in the menu layout (screen 5.1) follows this rule: round 1 on Friday, Jan 15, round 2 on Monday, Jan 18.

---

## 2. Dates, times and slots

C++17 has no calendar types, so the class diagram has two small classes:

- **`Date`** (year, month, day): `addDays`, `daysUntil`, `isBefore`, `equals`, `getWeekday`, `toString` (`2027-01-15`). Inside, it works with a day count, so adding days and finding the weekday are simple arithmetic. The constructor rejects a date that doesn't exist, such as 2027-02-29, by throwing.
- **`Time`** (hour, minute): `minutesUntil`, `addMinutes`, `isBefore`, `toString` (`17:20`). The constructor rejects a time such as 24:00 or 17:60.
- Lotfy writes both by Jan 2, so everyone can use them.

A venue has its `availableDays` and one time range, `opensAt` to `closesAt`, for all of them.

**Slots (FR-19a):** `Venue.getSlots(date, matchMinutes, breakMinutes)` returns nothing if the venue isn't open on that weekday. Otherwise the slots start at `opensAt` and repeat every `matchMinutes + breakMinutes`, as long as the match ends by `closesAt`. With the defaults (15 + 5), a venue open 17:00–18:00 has slots at 17:00, 17:20 and 17:40. The last match ends at 17:55.

- A match's `endTime` is `startTime.addMinutes(matchMinutes)`.
- **No usable slots (FR-19c)** means no venue has a slot on any of the 7 days from the start date. Seven days cover every weekday.

---

## 3. What a match holds

`Match` holds its round, date, `startTime`, `endTime` and score, and links to two teams, one venue and one referee.

- **Home and away:** `teamA` is the home team and `teamB` the away team, as in screens 5.1 and 2.10. `scoreA` is always `teamA`'s goals.
- **Score:** `scoreA` and `scoreB` are empty until a result is recorded. In C++17 they can be `std::optional<int>`. `hasResult()` is true once they are set.
- `setResult()` rejects a negative score by throwing (FR-24). `League.recordResult()` refuses a match that already has a result, and `editResult()` replaces it (FR-25).
- `setReferee()` is called only from `Referee.assignTo()`, so the match and the referee always agree.
- **Match numbers:** after placing, the matches are sorted by date, time and venue and numbered from 1. The No column in screen 5.1 counts up, and the organizer types that number to record a result (screen 2.10, `League.findMatch()`).
- **Stable objects (for Osama):** a match points to its teams, venue and referee, and a referee keeps pointers to its matches. `League` should keep these objects at fixed addresses, for example in a `std::vector<std::unique_ptr<Team>>`. Pointers into a plain `std::vector<Team>` break when the vector grows.

---

## 4. How scheduling and referees connect

1. **"At the same time" means the times overlap** on the same date: `a.startTime.isBefore(b.endTime) && b.startTime.isBefore(a.endTime)`. With the defaults, 17:00–17:15 and 17:20–17:35 don't overlap, so one referee can do both. `placeMatches()` and `Referee.isFree()` must use this same test.
2. **FR-19b:** a slot can be used only if fewer already-placed matches overlap it than there are referees in `getReferees()`. In the Must version, every approved referee is available whenever a venue is (FR-12a).
3. **No referees means no schedule.** `checkReady()` refuses. Without this check, rule 2 would block every slot.
4. **Assigning (FR-13a):** `assignReferees()` takes the matches in date and time order. For each match it picks, among the referees for whom `isFree(match)` is true, the one with the fewest matches. A tie goes to the referee who comes first in `getReferees()`. It then calls `assignTo(match)`, which checks `isFree()` again (FR-14) and calls `match.setReferee(this)`.
5. **Assigning can't fail.** Because of rule 2, a free referee always exists, so this step has no error case in the Must version, and the screen can say "Every match has a referee." If the Nice availability feature (FR-12a) is built later, a match can be left without a referee, and the error should name the match.
6. **Who writes it:** `assignReferees()` is in Lotfy's `Scheduler`, but the assignment logic is Amal's in the team plan. Proposal: Amal writes `Referee` and the body of `assignReferees()`, and Lotfy writes the rest of `Scheduler`.

With two referees, rule 4 gives the pattern in screen 5.1: Ahmed Sami and Omar Adel take turns.

---

## 5. What is checked before generating

`checkReady()` runs every check, then throws one error whose message lists all the problems, so the organizer can fix them in one go. Nothing changes when it throws.

| Check | Requirement | Uses |
|---|---|---|
| No results recorded yet | Section 7 | `getSchedule()`, `Match.hasResult()` |
| At least 2 teams | FR-2 | `getTeams()` |
| Every team has between `minPlayers` and `maxPlayers` players | FR-9, FR-1b | `Team.getPlayers()` |
| At least one venue with a usable slot | FR-19c | `getVenues()`, `Venue.getSlots()` |
| At least one approved referee | FR-19b, FR-34a | `getReferees()` |

The message is the one in the menu layout (screen 2.8). Following NFR-2, it says what is wrong and what to do:

```
[Error] Cannot generate the schedule:
 - Team "Red Eagles" has 3 players. Add at least 2 more (the minimum is 5).
 - No venue has available hours. Add a venue in League setup.
 - No referees are approved. Approve at least one referee.
```

- `League.addPlayer()` already enforces the maximum (FR-8). It is checked again here because the organizer can lower `maxPlayers` after players are added.
- A team below the minimum blocks generation. It is never quietly left out of the schedule.

---

## 6. Who prints the schedule

`ConsoleMenu` (Youssef) prints every screen, including Generate match schedule (2.8) and View schedule (5.1). `Scheduler` only computes and returns matches. It never uses `cout` or `cin` (NFR-10).

- The screens get their data from `League.getSchedule()`, `getMatchesByTeam()`, `getMatchesByRound()` and `getEndDate()`. These return matches in date and time order, so `ConsoleMenu` doesn't sort.
- The success message counts the matches and takes the highest round number: "Schedule generated: 6 matches in 3 rounds."

The schedule table is 78 characters wide, so it fits an 80-column console (NFR-3). Long names are cut to fit.

```
No   Rd  Date        Time   Home          Away          Venue       Referee
---  --  ----------  -----  ------------  ------------  ----------  ----------
  1   1  2027-01-15  17:00  Nile Lions    Delta Stars   City Park   Ahmed Sami
  2   1  2027-01-15  17:20  Red Eagles    Cairo Blues   City Park   Omar Adel
  3   2  2027-01-18  17:00  Nile Lions    Red Eagles    City Park   Ahmed Sami
  4   2  2027-01-18  17:20  Delta Stars   Cairo Blues   City Park   Omar Adel
  5   3  2027-01-21  17:00  Nile Lions    Cairo Blues   City Park   Ahmed Sami
  6   3  2027-01-21  17:20  Delta Stars   Red Eagles    City Park   Omar Adel

Last match: 2027-01-21
```

---

## 7. Generating again and locking

These are decided and drawn in both diagrams.

- **Generating again:** until the first result is recorded, the organizer can generate again. The new schedule replaces the old one, and the referees are assigned again.
- **Locking:** once any match has a result, `checkReady()` refuses with "Results have been recorded, so the schedule is locked and can't be generated again."
- The old schedule is deleted only after every check passes, so a refused attempt changes nothing.

**Two additions to the class diagram.** The team plan says every method in a sequence diagram must be in the class diagram, so these need an OK at today's review:

| Class | Owner | Add | Why |
|---|---|---|---|
| `League` | Osama | `+ clearSchedule()` | Deletes every match of the old schedule and tells each referee to forget them. `Scheduler.generate()` calls it after `checkReady()`. |
| `Referee` | Amal | `+ clearMatches()` | Empties the referee's match list. Without it, `isFree()` would still see the old matches and block referees for matches that no longer exist. |

**Still open** (not in the diagrams):

- Once results exist, should adding teams and changing venues or timing settings be locked too? (Osama, Mahmoud)
- If teams, venues or timing settings change while a schedule exists, before any result, should the schedule be deleted with a warning? `clearSchedule()` could do it. (Osama, Mahmoud)

---

## Who writes what

| Part | Who |
|---|---|
| `Match`, and `Scheduler` except `assignReferees()` | Lotfy |
| `Date`, `Time` | Lotfy, by Jan 2 |
| `Venue.getSlots()`, `League.generateSchedule()`, `clearSchedule()`, `getEndDate()` | Osama |
| `Referee`, including `clearMatches()`, and the body of `Scheduler.assignReferees()` | Amal (to confirm) |
| Screens 2.8 and 5.1 | Youssef |

## Changes since the Dec 28 version

The class diagram replaced the earlier proposals:

- `Date` and `Time` classes, not `int` minutes and an `OpeningHours` struct. A venue has one time range for all its open days.
- `Match` links to its teams, venue and referee instead of storing IDs. There is no `MatchStatus`; `hasResult()` does that job.
- No `countAvailableReferees()`. `placeMatches()` counts `getReferees()`, and `Referee.isFree()` checks overlaps.
- `checkReady()` throws one error instead of returning a list. The message still lists every problem.
- No `ScheduleView`. `ConsoleMenu` prints the schedule.
- Examples use the class diagram defaults: 15-minute matches, 5-minute breaks, 5 to 8 players.

## Sign-off

Tick your name, or reply in the team chat, by the end of the review on Dec 31.

- [ ] Osama: `League.clearSchedule()` (section 7), stable objects (section 3), the open questions
- [ ] Amal: `Referee.clearMatches()` (section 7), section 4, and who writes `assignReferees()`
- [ ] Habiba: section 3 (`teamA` is home, the score)
- [ ] Mahmoud: section 5, the open questions
- [ ] Youssef: sections 5 and 6 (they follow the menu layout, so nothing changes there)
- [ ] Everyone: section 1
