#!/usr/bin/env python3
import math


def get_player_pos() -> tuple[float, float, float]:
    while True:
        inp = input("Enter new coordinates as floats in format 'x,y,z': ")

        cords = inp.split(",")

        if len(cords) != 3:
            print("Invalid syntax")
            continue

        try:
            x = float(cords[0].strip())
            y = float(cords[1].strip())
            z = float(cords[2].strip())

            return (x, y, z)
        except ValueError as e:
            for cord in cords:
                try:
                    float(cord.strip())
                except ValueError:
                    error_cord = cord.strip()
                    print(f"Error on parameter'{error_cord}': {e}")
                    break


def main() -> None:
    print("=== Game Coordinate System ===")
    print()
    print("Get a first set of coordinates")
    pos1 = get_player_pos()
    print(f"Got a first tuple: {pos1}")
    print(f"It includes: X={pos1[0]}, Y={pos1[1]}, Z={pos1[2]}")

    dist_center = math.sqrt(
        (pos1[0] - 0)**2 +
        (pos1[1] - 0)**2 +
        (pos1[2] - 0)**2)
    print(f"Distance to center: {dist_center:.4f}")
    print()
    print("Get a second set of coordinates")
    pos2 = get_player_pos()
    dist_punkte = math.sqrt(
        (pos2[0] - pos1[0])**2 +
        (pos2[1] - pos1[1])**2 +
        (pos2[2] - pos1[2])**2)
    print(f"Distance between the 2 sets of coordinates: {dist_punkte:.4f}")


if __name__ == "__main__":
    main()
