def ft_seed_inventory(seed_type: str, quantity: int, unit: str) -> None:
    name = f"{seed_type.capitalize()} seeds:"

    if unit == "packets":
        print(f"{name} {quantity} packets available")
    elif unit == "grams":
        print(f"{name} {quantity} grams total")
    elif unit == "area":
        print(f"{name} covers {quantity} square meters")
    else:
        print("Unknown unit type")
