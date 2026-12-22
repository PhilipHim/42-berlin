#!/usr/bin/env python3
import random


def gen_player_achievements() -> set[str]:
    achievements_pool = [
        "Crafting Genius",
        "World Savior",
        "Master Explorer",
        "Collector Supreme",
        "Untouchable",
        "Boss Slayer",
        "Strategist",
        "Unstoppable",
        "Speed Runner",
        "Survivor",
        "Treasure Hunter",
        "First Steps",
        "Sharp Mind",
        "Hidden Path Finder"
    ]
    num = random.randint(5, 9)
    selection = random.sample(achievements_pool, num)
    return set(selection)


def main() -> None:
    print("=== Achievement Tracker System ===")
    print()

    player_names = ["Alice", "Bob", "Charlie", "Dylan"]
    player_data = {}
    for i in player_names:
        achvmt = gen_player_achievements()
        player_data[i] = achvmt
        print(f"Player {i}: {achvmt}")
    print()

    all_distinct = player_data["Alice"].union(
        player_data["Bob"],
        player_data["Charlie"],
        player_data["Dylan"]
    )
    print(f"All distinct achievements: {all_distinct}")
    print()

    common = player_data["Alice"].intersection(
        player_data["Bob"],
        player_data["Charlie"],
        player_data["Dylan"]
    )
    print(f"Common achievements: {common}")
    print()

    for name in player_names:
        others_combined: set[str] = set()
        for other_name in player_names:
            if other_name != name:
                others_combined = others_combined.union(
                    player_data[other_name]
                )
        unique_to_player = player_data[name].difference(others_combined)
        print(f"Only {name} has: {unique_to_player}")
    print()

    for name in player_names:
        missing_achievements = all_distinct.difference(player_data[name])
        print(f"{name} is missing: {missing_achievements}")


if __name__ == "__main__":
    main()
