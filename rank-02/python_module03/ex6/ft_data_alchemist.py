#!/usr/bin/env python3
import random


def main() -> None:
    print("=== Game Data Alchemist ===")
    print()
    lst = ['Alice', 'bob', 'Charlie', 'dylan',
           'Emma', 'Gregory', 'john', 'kevin', 'Liam']

    print("Initial list of players:", lst)
    newlst = [i.capitalize() for i in lst]
    print("New list with all names capitalized:", newlst)
    caplst = [i for i in lst if i == i.capitalize()]
    print("New list of capitalized names only:", caplst)

    dct = {name: random.randint(1, 1000) for name in newlst}
    print("Score dict:", dct)

    avg = round(sum(dct.values()) / len(dct), 2)
    print(f"Score average is {avg}")

    highdct = {name: score for name, score in dct.items() if score > avg}
    print("High scores:", highdct)


if __name__ == "__main__":
    main()
