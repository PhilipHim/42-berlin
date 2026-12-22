#!/usr/bin/env python3
import random
from typing import Generator, List, Tuple


def consume_event(lst: List[Tuple[str, str]]
                  ) -> Generator[Tuple[str, str], None, None]:
    while len(lst) > 0:
        index = random.randint(0, len(lst) - 1)
        event = lst.pop(index)
        yield event


def gen_event() -> Generator[tuple[str, str], None, None]:
    PLAYERS = ["bob", "alice", "dylan", "charlie"]
    ACTIONS = ["run", "eat", "sleep", "grab",
               "move", "climb", "swim", "release", "use"]
    while True:
        player = random.choice(PLAYERS)
        actions = random.choice(ACTIONS)
        yield (player, actions)


def main() -> None:
    print("=== Game Data Stream Processor ===")
    g = gen_event()

    for i in range(1000):
        event = next(g)
        print(f"Event {i}: Player {event[0]} did action {event[1]}")

    event_list: List[Tuple[str, str]] = []
    for _ in range(10):
        event = next(g)
        event_list.append(event)

    print(f"Built list of 10 events: {event_list}")

    for event in consume_event(event_list):
        print(f"Got event from list: {event}")
        print(f"Remains in list: {event_list}")


if __name__ == "__main__":
    main()
