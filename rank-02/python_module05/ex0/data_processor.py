#!/usr/bin/env python3
from abc import ABC, abstractmethod
from typing import Any


class DataProcessor(ABC):
    def __init__(self) -> None:
        self.queue: list[tuple[int, str]] = []
        self.processed: int = 0

    @abstractmethod
    def validate(self, data: Any) -> bool:
        pass

    @abstractmethod
    def ingest(self, data: Any) -> None:
        pass

    def output(self) -> tuple[int, str]:
        return self.queue.pop(0)


class NumericProcessor(DataProcessor):
    def validate(self, data: Any) -> bool:
        # 1. Ist es eine einzelne Zahl?
        if isinstance(data, (int, float)) and not isinstance(data, bool):
            return True

        # 2. Ist es eine Liste voller Zahlen?
        if isinstance(data, list) and data:
            return all(
                isinstance(x, (int, float)) and not isinstance(x, bool)
                for x in data
            )

        # Wenn weder 1. noch 2. zutrifft:
        return False

    def ingest(self, data: Any) -> None:
        if not self.validate(data):
            raise ValueError("Improper numeric data")
        items = data if isinstance(data, list) else [data]
        for item in items:
            self.queue.append((self.processed, str(item)))
            self.processed += 1


class TextProcessor(DataProcessor):
    def validate(self, data: Any) -> bool:
        if isinstance(data, str):
            return True

        if isinstance(data, list) and data:
            return all(isinstance(x, str) for x in data)

        return False

    def ingest(self, data: Any) -> None:
        if not self.validate(data):
            raise ValueError("Improper text data")
        items = data if isinstance(data, list) else [data]
        for item in items:
            self.queue.append((self.processed, str(item)))
            self.processed += 1


class LogProcessor(DataProcessor):
    def validate(self, data: Any) -> bool:
        if isinstance(data, dict):
            return all(
                isinstance(k, str) and isinstance(v, str)
                for k, v in data.items()
            )

        if isinstance(data, list) and data:
            return all(
                isinstance(d, dict) and all(
                    isinstance(k, str) and isinstance(v, str)
                    for k, v in d.items()
                )
                for d in data
            )

        return False

    def ingest(self, data: Any) -> None:
        if not self.validate(data):
            raise ValueError("Improper log data")
        items = data if isinstance(data, list) else [data]
        for item in items:
            formatted_log = ": ".join(item.values())
            self.queue.append((self.processed, formatted_log))
            self.processed += 1


def main() -> None:
    print("=== Code Nexus - Data Processor ===\n")
    print("Testing Numeric Processor...")
    np = NumericProcessor()
    print(f"Trying to validate input '42': {np.validate(42)}")
    print(f"Trying to validate input 'Hello': {np.validate('Hello')}")
    try:
        print(
            "Test invalid ingestion of string 'foo' "
            "without prior validation:"
        )
        np.ingest("foo")
    except ValueError as e:
        print(f"Got exception: {e}")
    num_lst: list[int] = [1, 2, 3, 4, 5]
    print("Processing data:", num_lst)
    np.ingest(num_lst)
    print("Extracting 3 values...")
    for _ in range(3):
        num, val = np.output()
        print(f"Numeric value {num}: {val}")

    print("\nTesting Text Processor...")
    tp = TextProcessor()
    print(f"Trying to validate input '42': {tp.validate(42)}")
    txt_lst: list[str] = ['Hello', 'Nexus', 'World']
    print("Processing data:", txt_lst)
    tp.ingest(txt_lst)
    print("Extracting 3 values...")
    for _ in range(1):
        num, val = tp.output()
        print(f"Text value {num}: {val}")

    print("\nTesting Log Processor...")
    lp = LogProcessor()
    print(f"Trying to validate input 'Hello': {lp.validate('Hello')}")
    log_data = [
        {'log_level': 'NOTICE', 'log_message': 'Connection to server'},
        {'log_level': 'ERROR', 'log_message': 'Unauthorized access!!'}
    ]
    print("Processing data:", log_data)
    lp.ingest(log_data)

    print("Extracting 2 values...")
    for _ in range(2):
        rank, val = lp.output()
        print(f"Log entry {rank}: {val}")


if __name__ == "__main__":
    main()
