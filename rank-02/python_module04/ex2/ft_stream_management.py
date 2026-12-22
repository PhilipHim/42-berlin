#!/usr/bin/env python3
import sys


def main() -> None:
    if len(sys.argv) != 2:
        print("Usage: ft_stream_management.py <file>")
        return

    filename: str = sys.argv[1]

    print("=== Cyber Archives Recovery & Preservation ===")
    print(f"Accessing file '{filename}'")

    try:
        f = open(filename)
        content: str = f.read()

        print("---")
        print()
        print(content)
        print("---")

        f.close()
        print(f"File '{filename}' closed.")

    except OSError as e:
        print(
            f"[STDERR] Error opening file '{filename}': {e}", file=sys.stderr)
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

    sys.stdout.write("Enter new file name (or empty): ")
    sys.stdout.flush()
    new_filename: str = sys.stdin.readline().strip()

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
            print(
                f"[STDERR] Error opening file '{new_filename}': {e}",
                file=sys.stderr)
            print("Data not saved.")


if __name__ == "__main__":
    main()
