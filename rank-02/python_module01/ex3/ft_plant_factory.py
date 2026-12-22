#!/usr/bin/env python3


class Plant:

    def __init__(self, name: str, height: float, age_days: int) -> None:
        self.name = name
        self.height = height
        self.age_days = age_days

    def show(self) -> None:
        print(f"Created: {self.name}: {round(self.height, 1)}cm,"
              f" {self.age_days} days old")


def main() -> None:
    print("=== Plant Factory Output ===")

    rose = Plant("Rose", 25.0, 30)
    rose.show()

    oak = Plant("Oak", 200.0, 365)
    oak.show()

    cactus = Plant("Cactus", 5.0, 90)
    cactus.show()

    sunflower = Plant("Sunflower", 80.0, 45)
    sunflower.show()

    fern = Plant("Fern", 15.0, 120)
    fern.show()


if __name__ == "__main__":
    main()
