#!/usr/bin/env python3


class Plant:
    name: str
    height: float
    age_days: int
    growth: float

    def show(self) -> None:
        print(f"{self.name}: {round(self.height, 1)}cm,"
              f" {self.age_days} days old")

    def grow(self) -> None:
        self.height += self.growth

    def age(self) -> None:
        self.age_days += 1


def main() -> None:
    print("=== Garden Plant Growth ===")

    rose = Plant()
    rose.name = "Rose"
    rose.height = 25.0
    rose.age_days = 30
    rose.growth = 0.8

    start_height: float = rose.height

    rose.show()

    for i in range(1, 8):
        print(f"=== Day {i} ===")
        rose.grow()
        rose.age()
        rose.show()

    week_growth: float = rose.height - start_height
    print(f"Growth this week: {round(week_growth, 1)}cm")


if __name__ == "__main__":
    main()
