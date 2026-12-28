# Scheduling: answers to the open questions

**Author:** Lotfy (Scheduling) · **Date:** Dec 28, 2026 · **Status:** Proposal, to be agreed before the design freeze on Dec 31

The requirements leave a few questions open where the scheduler meets other people's classes. This file proposes an answer to each one so we can finish the diagrams and the class diagram. If you disagree with a point that names you, say so before Dec 31. After the freeze these are the rules, and the test cases should use them.

## Summary

| # | Question | Decision | Needs OK from |
|---|---|---|---|
| 1 | What does "2 rest days" mean? | 2 full days with no match between two matches. A team that plays on Friday plays next on Monday at the earliest. | Everyone (changes FR-18), Amal (test cases) |
| 2 | How are dates and times stored? | A small `Date` class (C++17 has no calendar). Times are `int` minutes after midnight. Venues store opening hours per weekday. | Osama |
| 3 | Where does the score live? | Inside `Match`. No separate `Result` class. `Match` stores IDs, not pointers. | Habiba, Osama |
| 4 | How do scheduling and referees connect? | "Same time" means the times overlap. The scheduler never overlaps more matches than there are referees. No referees means no schedule. | Amal |
| 5 | Who checks squad sizes before generating? | The scheduler checks all preconditions in one place and lists every problem at once. | Mahmoud |
| 6 | Who prints the schedule? | Lotfy, in `ScheduleView` (`src/ui/`). The scheduler itself never prints. | Youssef |
| R | What happens to the schedule when data changes? | It can be regenerated until the first result is recorded, then it is locked. | Osama, Mahmoud, Habiba |

---

## 1. What "2 rest days" means

**Decision:** `minRestDays` is the number of full days with no match between two matches of the same team. With the default of 2, a team that plays on Friday can play again on Monday at the earliest.

| Last match | `minRestDays` | Earliest next match |
|---|---|---|
| Fri, Jan 15, 2027 | 0 | Sat, Jan 16 |
| Fri, Jan 15, 2027 | 2 (default) | Mon, Jan 18 |
| Fri, Jan 15, 2027 | 3 | Tue, Jan 19 |

- In code, two matches of the same team must be more than `minRestDays` days apart: `abs(a.daysUntil(b)) > minRestDays`.
- This also covers FR-17 (never two matches on one day), even when `minRestDays` is 0.
- The check runs against **every** match the team already has, before and after the new date, because the scheduler may fill an earlier gap.
- Only dates count, not hours. A 9 PM match and a 5 PM match three days later are 3 days apart.
- `minRestDays` must be 0 or more. The league settings screen checks this.

**Proposed FR-18 wording:** "The system shall leave at least `minRestDays` full days without a match between two matches of the same team (default: 2)."

---

## 2. How dates and times are stored

C++17 has no calendar types (`std::chrono` only gets them in C++20), and NFR-11 requires C++17.

**Decision:**

- Dates use a small `Date` class. Inside, it converts the date to a day number, so adding days and finding the weekday are simple arithmetic.
- Times are plain `int` minutes after midnight. 17:00 is `1020`. Two helper functions convert to and from `"HH:MM"`.
- A venue stores its opening hours as a list of `(weekday, open, close)` entries.

```cpp
class Date {
public:
    Date(int year, int month, int day);
    static bool isValid(int year, int month, int day);        // handles leap years
    static bool parse(const std::string& text, Date& result);  // "YYYY-MM-DD"
    Date addDays(int days) const;
    int daysUntil(const Date& other) const;  // other minus this; negative if other is earlier
    int dayOfWeek() const;                   // 0 = Sunday ... 6 = Saturday
    std::string toString() const;            // "YYYY-MM-DD"
    bool operator<(const Date& other) const;
    bool operator==(const Date& other) const;
private:
    int year, month, day;
};

std::string formatTime(int minutes);                     // 1020 -> "17:00"
bool parseTime(const std::string& text, int& minutes);   // "17:00" -> 1020

struct OpeningHours {
    int dayOfWeek;    // 0 = Sunday ... 6 = Saturday
    int openMinute;   // 17:00 -> 1020
    int closeMinute;  // must be after openMinute; no hours past midnight
};
```

- "Daily from 5 PM to 10 PM" is seven `OpeningHours` entries. The venue screen can offer an "every day" shortcut that creates them.
- **Time slots (FR-19a):** on each open day, slots start at `openMinute` and then every `matchLength + breakLength` minutes. A slot can be used only if the match ends by `closeMinute`. For example, a venue open 17:00–22:00 with 90-minute matches and a 15-minute break has slots at 17:00, 18:45 and 20:30. The last one ends exactly at 22:00.
- **"No usable slots" (FR-19c)** means there are no venues, or no venue is open for at least `matchLength` minutes on any day.
- Youssef's input validation uses `Date::parse` and `parseTime`, so dates and times are checked the same way everywhere.
- Lotfy writes `Date` and the two helpers by Jan 2, so the class skeleton can use them.

---

## 3. Where the score lives

**Decision:** The score is stored inside `Match`. There is no separate `Result` class.

- A match has at most one result, so a separate class adds nothing.
- FR-24 ("a result for a match that is not in the schedule") becomes "there is no match with this ID".
- FR-25 ("no second result") becomes a check of `isPlayed()`.
- Lotfy writes `Match`, including `setResult`. Habiba's result code does every check first: the match exists, the scores are not negative, and the match isn't already played unless this is an edit. Only then does it call `setResult` and update the standings, so a rejected result changes nothing (NFR-5).
- To edit a result (FR-25), Habiba's code reads the old score with `getHomeGoals()` and `getAwayGoals()`, removes it from the standings, then calls `setResult` with the new score.

`Match` stores **IDs, not pointers**, for its teams, venue and referee. Pointers into a `std::vector` become invalid when the vector grows, and IDs are easy to save to a file (FR-33). IDs start at 1, and `0` means "none".

```cpp
enum class MatchStatus { Scheduled, Played };

class Match {
public:
    Match(int id, int round, int homeTeamId, int awayTeamId,
          int venueId, const Date& date, int startMinute, int endMinute);

    int getId() const;
    int getRound() const;          // round-robin round, from 1
    int getHomeTeamId() const;
    int getAwayTeamId() const;
    int getVenueId() const;
    Date getDate() const;
    int getStartMinute() const;
    int getEndMinute() const;      // start + match length, fixed when scheduled
    bool involves(int teamId) const;
    bool overlaps(const Match& other) const;   // same date and the times overlap (see section 4)

    int getRefereeId() const;      // 0 until a referee is assigned
    void setRefereeId(int refereeId);           // called by Amal's code

    bool isPlayed() const;
    int getHomeGoals() const;
    int getAwayGoals() const;
    void setResult(int homeGoals, int awayGoals);  // called by Habiba's code; sets status to Played

private:
    int id, round, homeTeamId, awayTeamId, venueId, refereeId;
    Date date;
    int startMinute, endMinute;
    MatchStatus status;
    int homeGoals, awayGoals;
};
```

---

## 4. How scheduling and referees connect

**Decision:**

1. **"At the same time" means the times overlap** on the same date: `a.startMinute < b.endMinute && b.startMinute < a.endMinute`.
   A 17:00–18:30 match and an 18:00–19:30 match at another venue need two referees. A 17:00–18:30 match and an 18:45–20:15 match can share one. `Match::overlaps` holds this rule, and Amal's FR-14 check calls the same function, so the two features can't disagree.
2. **The scheduler asks Amal's code how many referees are available** for a slot:
   ```cpp
   int countAvailableReferees(const League& league, const Date& date,
                              int startMinute, int endMinute) const;
   ```
   In the Must version (FR-12a), this returns the number of referees in the referee list. If the Nice availability feature is built later, it returns only the referees available at that time, and the scheduler doesn't change.
3. **FR-19b rule:** a slot can be used only if fewer than `countAvailableReferees(...)` already-placed matches overlap it.
4. **No referees means no schedule.** Generation is refused with "No referees are registered. Add at least one referee before generating the schedule." Without this check, the rule above would block every slot and the scheduler would search forever.
5. **Amal assigns referees after scheduling (FR-13a), in date and time order**, picking the available referee with the fewest matches. Because of rule 3, an available referee always exists in the Must version. With the Nice availability feature, a match can end up with no available referee. The system then says which match.

**Proposed BR-5 wording:** "A referee cannot be assigned to two matches whose times overlap on the same date."

---

## 5. Who checks squad sizes before generating

**Decision:** The scheduler checks every precondition in one place, `Scheduler::checkCanGenerate`. It lists **all** problems at once, so the organizer can fix them in one go.

| Check | Requirement |
|---|---|
| No results recorded yet | Rule R2 below |
| At least 2 teams | FR-2 |
| Every team has between `minPlayers` and `maxPlayers` players | FR-9, FR-1b |
| At least one venue with a usable slot | FR-19c |
| At least one referee | FR-19b |

Example message. Following NFR-2, it says what is wrong and what to do:

```
Cannot generate the schedule:
 - Team "Red Eagles" has 9 players. Add at least 2 more (the minimum is 11).
 - No referees are registered. Add at least one referee.
```

- Mahmoud's code still enforces the maximum when a player is added (FR-8). The minimum can't be checked at that point, because a team fills up one player at a time, so the scheduler checks it.
- The scheduler needs `Team::getId()`, `Team::getName()` and `Team::getPlayerCount()` from Mahmoud, and `getMinPlayers()` and `getMaxPlayers()` from `League`.
- A team below the minimum blocks generation. It is never quietly left out of the schedule.

---

## 6. Who prints the schedule

**Decision:** The schedule screen is part of the scheduling feature, so Lotfy writes it. The logic and the printing stay in separate files (NFR-10).

- `Scheduler` (`src/services/`) only computes and returns data. It never uses `cout` or `cin`.
- `ScheduleView` (`src/ui/`) prints the table, asks whether to show all matches, one team's or one round's (FR-20), and shows the end date (FR-19d).
- Youssef's menu calls `ScheduleView`. `ScheduleView` reads numbers through Youssef's shared input helpers, so every screen validates input the same way (FR-32, NFR-4).
- Suggested for Habiba: the same split for the standings table (`StandingsView`).

The table is 78 characters wide, so it fits an 80-column console (NFR-3). Matches are sorted by date and time, long names are cut to fit, and `-` means no referee has been assigned yet.

```
No   Rd  Date        Time   Home          Away          Venue       Referee
---  --  ----------  -----  ------------  ------------  ----------  ----------
  1   1  2027-01-15  17:00  Nile Lions    Delta Stars   City Park   Ahmed Sami
  2   1  2027-01-15  18:45  Red Eagles    Cairo Blues   City Park   Omar Adel
  3   1  2027-01-15  20:30  Giza United   Port Sharks   City Park   Ahmed Sami

Last match: 2027-01-27
```

---

## Related rules

These follow from the answers above and touch the same classes.

- **R1. Regenerating.** Until the first result is recorded, the organizer can generate again. The new schedule replaces the old one, and referees are assigned again.
- **R2. Locking.** Once the first result is recorded, the schedule is locked. Generating is refused, teams can't be added or removed, and the timing settings can't change. The message is "The schedule is locked because results have been recorded."
- **R3. Changes before the first result.** If teams, venues or timing settings change while a schedule exists, the organizer is warned and the schedule is deleted, to be generated again. This keeps the schedule in line with the data.

---

## Class diagram changes (for Osama)

| Class | Owner | Change |
|---|---|---|
| `Date` | Lotfy | New. See section 2. |
| `OpeningHours` | Osama | New struct, held by `Venue`. See section 2. |
| `Venue` | Osama | Add `int id`, a list of `OpeningHours`, and `getHoursOn(int dayOfWeek)`. |
| `League` | Osama | Settings getters: `getStartDate()`, `getMatchLength()`, `getBreakLength()`, `getMinRestDays()`, `getMinPlayers()`, `getMaxPlayers()`. Holds the matches: `getMatches()`, `findMatch(int id)` (returns `nullptr` if there is no such match), `addMatch()`, `clearSchedule()`, `hasResults()`. |
| `Team` | Mahmoud | Add `int id` and `getPlayerCount()`. |
| `Match` | Lotfy | New. See section 3. |
| `Scheduler` | Lotfy | New service that holds no data of its own. See below. |
| `ScheduleView` | Lotfy | New UI class. See section 6. |
| Referee assignment | Amal | `countAvailableReferees(...)` (section 4). Uses `Match::overlaps` and `Match::setRefereeId`. |
| Result entry | Habiba | Uses `Match::isPlayed`, `getHomeGoals`, `getAwayGoals` and `setResult`. |

```cpp
class Scheduler {
public:
    // One message per problem; an empty list means generation can go ahead.
    std::vector<std::string> checkCanGenerate(const League& league) const;
    // Runs the checks, then fills the league with matches.
    // Returns false and fills errors if generation is refused.
    bool generate(League& league, std::vector<std::string>& errors) const;
    std::vector<Match> getMatchesForTeam(const League& league, int teamId) const;
    std::vector<Match> getMatchesForRound(const League& league, int round) const;
    Date getEndDate(const League& league) const;   // date of the last match
};
```

All names here are proposals. Whatever goes into the class diagram on Dec 31 is final (NFR-8).

---

## Sign-off

Tick your name, or reply in the team chat, by Dec 30. Anything still open on Dec 31 is decided at the design review.

- [ ] Osama: section 2, rules R1–R3, class diagram changes
- [ ] Amal: sections 1 and 4, and the test cases use these rules
- [ ] Habiba: section 3, rule R2
- [ ] Mahmoud: section 5, rule R3
- [ ] Youssef: section 6
- [ ] Everyone: section 1 (changes FR-18)
