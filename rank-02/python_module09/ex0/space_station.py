#!/usr/bin/env python3
from datetime import datetime

from pydantic import BaseModel, Field, ValidationError


class SpaceStation(BaseModel):
    station_id: str = Field(min_length=3, max_length=10)
    name: str = Field(min_length=1, max_length=50)
    crew_size: int = Field(ge=1, le=20)
    power_level: float = Field(ge=0.0, le=100.0)
    oxygen_level: float = Field(ge=0.0, le=100.0)
    last_maintenance: datetime
    is_operational: bool = True
    notes: str | None = Field(default=None, max_length=200)


def show_station(station: SpaceStation) -> None:
    status = "Operational" if station.is_operational else "Offline"
    print("Valid station created:")
    print(f"ID: {station.station_id}")
    print(f"Name: {station.name}")
    print(f"Crew: {station.crew_size} people")
    print(f"Power: {station.power_level}%")
    print(f"Oxygen: {station.oxygen_level}%")
    print(f"Status: {status}")


def first_error(error: ValidationError) -> str:
    return error.errors()[0]["msg"]


def main() -> None:
    print("Space Station Data Validation")
    print("========================================")
    # a timestamp string is enough, Pydantic turns it into datetime
    station = SpaceStation.model_validate(
        {
            "station_id": "ISS001",
            "name": "International Space Station",
            "crew_size": 6,
            "power_level": 85.5,
            "oxygen_level": 92.3,
            "last_maintenance": "2024-03-01T10:00:00",
            "is_operational": True,
        }
    )
    show_station(station)
    print("========================================")
    print("Expected validation error:")
    try:
        SpaceStation.model_validate(
            {
                "station_id": "ISS001",
                "name": "Broken Station",
                "crew_size": 25,
                "power_level": 85.5,
                "oxygen_level": 92.3,
                "last_maintenance": "2024-03-01T10:00:00",
            }
        )
    except ValidationError as error:
        print(first_error(error))


if __name__ == "__main__":
    main()
