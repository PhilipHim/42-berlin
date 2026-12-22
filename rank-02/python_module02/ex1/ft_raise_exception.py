#!/usr/bin/env python3

def input_temperature(temp_str: str) -> int:

    temp: int = int(temp_str)
    if temp > 40:
        raise ValueError(f"{temp} is too hot for plants(max 40°C)")
    elif temp < 0:
        raise ValueError(f"{temp} is too cold for plants (min 0°C)")

    return temp


def test_temperature() -> None:

    data_valid: str = "25"
    print(f"Input data is '{data_valid}'")
    try:
        temp = input_temperature(data_valid)
        print(f"Temperature is now {temp}°C")
    except ValueError as e:
        print(f"Caught input_temperature error: {e}")

    print()

    data_invalid: str = "abc"
    print(f"Input data is '{data_invalid}'")
    try:
        temp = input_temperature(data_invalid)
        print(f"Temperature is now {temp}°C")
    except ValueError as e:
        print(f"Caught input_temperature error: {e}")

    print()

    data_hot: str = "100"
    print(f"Input data is '{data_hot}'")
    try:
        temp = input_temperature(data_hot)
        print(f"Temperature is now {temp}°C")
    except ValueError as e:
        print(f"Caught input_temperature error: {e}")

    print()

    data_cold: str = "-50"
    print(f"Input data is '{data_cold}'")
    try:
        temp = input_temperature(data_cold)
        print(f"Temperature is now {temp}°C")
    except ValueError as e:
        print(f"Caught input_temperature error: {e}")


def main() -> None:
    print("=== Garden Temperature ===")
    print()
    test_temperature()
    print()
    print("All tests completed - program didn't crash!")


if __name__ == "__main__":
    main()
