# ACM EXPRESS solution

`src.hpp` implements the required inheritance tree and uses the judge's
`base.hpp`. Each print override calls its parent implementation. Copies preserve
all inherited state; train objects own independent station arrays and implement
copy construction, assignment, and destruction.

Dates compare lexicographically. Car progress uses the specified 360-day calendar
and double division before multiplication. Train status uses binary search for
the first station whose date is at least the query date, distinguishing exact
station arrivals from travel between stations. A zero-station train waits at
departure until its delivery date; the statement does not specify this case.

Status queries cost O(1) for mail, air, and car, and O(log n) for a train with n
stations. Train storage and copying cost O(n). Pointer swapping costs O(1).

## Local validation

The advertised `/workspace/data/055/data_test/` directory was unavailable.
The regression test uses a local mock base class located only under `tests/`:

```sh
g++ -std=c++11 -Wall -Wextra -Wpedantic -fsanitize=address,undefined -g -Itests tests/test.cpp -o /tmp/acm-express-tests
/tmp/acm-express-tests
```

Passed: date input and comparisons, every air/train status boundary, cross-year
car mileage, polymorphic copying and deletion, train deep copies and
self-assignment, print chaining, and swapping different derived types.

## Judge results

- Submission 879498: compile error because the provided Git submission client
  sent a repository URL that this judge compiled literally as `src.hpp`.
- Added `--source-file` to the client to send the header contents through the
  same API and language setting.
- Submission 879501: accepted, 100/100, all 20 test groups passed. Maximum
  individual test time was 421 ms (800 ms limit); peak memory was 190296064
  bytes (256 MiB limit).

Two of the five allowed submissions were used. The accepted solution is in
commit b293f3a; the client correction is in commit 795b9c8. Both pushes were
verified by comparing local HEAD with `git ls-remote` before submission.
