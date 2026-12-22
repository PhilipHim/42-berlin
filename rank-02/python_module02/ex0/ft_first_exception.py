#!/usr/bin/env python3


def input_temperature(temp_str: str) -> int:
    return int(temp_str)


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


def main() -> None:
    print("=== Garden Temperature ===")
    print()
    test_temperature()
    print()
    print("All tests completed - program didn't crash!")


if __name__ == "__main__":
    main()
