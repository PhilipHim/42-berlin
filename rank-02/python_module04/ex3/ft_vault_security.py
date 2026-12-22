#!/usr/bin/env python3


def secure_archive(
    filename: str, action: str = "read", content: str = ""
) -> tuple[bool, str]:
    try:
        if action == "write":
            with open(filename, "w") as file:
                file.write(content)
                return (True, "Content successfully written to file")
        else:
            with open(filename) as file:
                data: str = file.read()
                return (True, data)
    except OSError as e:
        return (False, str(e))


def main() -> None:
    print("=== Cyber Archives Security ===")

    print("Using 'secure_archive' to read from a nonexistent file:")
    res1 = secure_archive("/not/existing/file")
    print(res1)

    print("Using 'secure_archive' to read from an inaccessible file:")
    res2 = secure_archive("/etc/master.passwd")
    print(res2)

    print("Using 'secure_archive' to read from a regular file:")
    res3 = secure_archive("ancient_fragment.txt")
    print(res3)

    print("Using 'secure_archive' to write previous content to a new file:")
    if res3[0]:
        file_content = res3[1]
    else:
        file_content = ""

    res4 = secure_archive("transformed_file.txt", "write", file_content)
    print(res4)


if __name__ == "__main__":
    main()
