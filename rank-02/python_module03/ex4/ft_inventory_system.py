#!/usr/bin/env python3
import sys


def main() -> None:
    print("=== Inventory System Analysis ===")
    inventory: dict[str, int] = {}

    for arg in sys.argv[1:]:
        if ":" not in arg:
            print(f"Error - invalid parameter '{arg}'")
            continue

        parts = arg.split(":")
        if len(parts) != 2:
            print(f"Error - invalid parameter '{arg}'")
            continue

        name = parts[0]
        quantity_str = parts[1]

        if name in inventory:
            print(f"Redundant item '{name}' - discarding")
            continue

        try:
            quantity = int(quantity_str)
            inventory[name] = quantity
        except ValueError:
            print(
                f"Quantity error for '{name}': "
                "invalid literal for int() with base 10: '{quantity_str}'")
            continue

    if not inventory:
        print("Inventory error: inventory is empty")
        return

    print(f"Got inventory: {inventory}")

    item_list = list(inventory.keys())
    print(f"Item list: {item_list}")

    total_quantity = sum(inventory.values())
    print(f"Total quantity of the {len(inventory)} items: {total_quantity}")

    for item in inventory:
        prozent = (inventory[item] / total_quantity) * 100
        print(f"Item {item} represents {round(prozent, 1)}%")

    most_item = item_list[0]
    least_item = item_list[0]

    for item in inventory:
        if inventory[item] > inventory[most_item]:
            most_item = item
        if inventory[item] < inventory[least_item]:
            least_item = item

    print(
        f"Item most abundant: {most_item} with quantity "
        f"{inventory[most_item]}")
    print(
        f"Item least abundant: {least_item} with quantity "
        f"{inventory[least_item]}")

    inventory.update({"magic_item": 1})
    print(f"Updated inventory: {inventory}")


if __name__ == "__main__":
    main()
