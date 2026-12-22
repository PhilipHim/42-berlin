#!/usr/bin/env python3
import sys


def main() -> None:
    if len(sys.argv) != 2:
        print("Usage: ft_archive_creation.py <file>")
        return

    filename: str = sys.argv[1]

    print("=== Cyber Archives Recovery & Preservation ===")
    print(f"Accessing file '{filename}'")

    try:
        f = open(filename)
        content: str = f.read()

        print("---\n")
        print(content)
        print("---")

        f.close()
        print(f"File '{filename}' closed.")

    except OSError as e:
        print(f"Error opening file '{filename}': {e}")
        return

    transformed: str = ""
    for char in content:
        if char == "\n":
            transformed = transformed + "#\n"
        else:
            transformed = transformed + char
    print()
    print("Transform data:")
    print("---")
    print()
    print(transformed)
    print("---")

    new_filename: str = input("Enter new file name (or empty): ")

    if new_filename == "":
        print("Not saving data.")
        return
    else:
        print(f"Saving data to '{new_filename}'")
        try:
            out = open(new_filename, "w")
            out.write(transformed)
            out.close()
            print(f"Data saved in file '{new_filename}'")
        except OSError as e:
            print(f"Error saving file '{new_filename}': {e}")


if __name__ == "__main__":
    main()
