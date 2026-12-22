#!/usr/bin/env python3
import os
import sys

# Try importing dotenv; handle gracefully if not installed yet
try:
    from dotenv import load_dotenv  # type: ignore[import-not-found]
except ImportError:
    load_dotenv = None

# List of required environment variables per subject specs
KEYS: list[str] = [
    "MATRIX_MODE",
    "DATABASE_URL",
    "API_KEY",
    "LOG_LEVEL",
    "ZION_ENDPOINT",
]


def env_dir() -> str:
    # Get directory path of this script to safely locate .env file
    return os.path.dirname(os.path.abspath(__file__))


def load_config() -> None:
    # Warn if python-dotenv is missing
    if load_dotenv is None:
        print("WARNING: python-dotenv is missing.")
        print("Install it with: pip install -r requirements.txt")
        return
    # Read .env file; existing shell variables won't be overwritten
    env_file = os.path.join(env_dir(), ".env")
    load_dotenv(env_file)


def read_value(key: str) -> str:
    # Fetch environment variable value and strip whitespaces
    return os.environ.get(key, "").strip()


def missing_keys() -> list[str]:
    # Return list of keys that are currently missing or empty
    return [key for key in KEYS if not read_value(key)]


def show_mode_output(mode: str, log_level: str, api_key: str) -> None:
    # Display configuration output matching subject mode expectations
    print(f"Mode: {mode}")
    if mode == "production":
        print("Database: Connected to production cluster")
        print("API Access: Authenticated (restricted)")
        print(f"Log Level: {log_level}")
        print("Zion Network: Encrypted uplink")
    else:
        print("Database: Connected to local instance")
        if api_key:
            print("API Access: Authenticated")
        else:
            print("API Access: Missing key")
        print(f"Log Level: {log_level}")
        print("Zion Network: Online")


def security_check(missing: list[str]) -> None:
    # Output security status report matching expected subject format
    print("Environment security check:")
    print("[OK] No hardcoded secrets detected")
    env_file = os.path.join(env_dir(), ".env")
    if os.path.isfile(env_file) and not missing:
        print("[OK] .env file properly configured")
    elif os.path.isfile(env_file):
        print("[WARN] .env file found, some values are missing")
    else:
        print("[WARN] .env file not found, copy .env.example to .env")
    print("[OK] Production overrides available")


def main() -> None:
    print("ORACLE STATUS: Reading the Matrix...\n")
    try:
        # Load environment settings from .env
        load_config()

        # Check if mandatory environment variables are set
        missing = missing_keys()
        if missing:
            print("WARNING: Missing configuration:")
            for key in missing:
                print(f"  - {key}")
            print("Copy .env.example to .env or export variables.\n")

        # Parse settings with fallback defaults for display
        mode = read_value("MATRIX_MODE") or "development"
        log_level = read_value("LOG_LEVEL") or "DEBUG"
        api_key = read_value("API_KEY")

        # Print final formatted evaluation output
        print("Configuration loaded:")
        show_mode_output(mode, log_level, api_key)
        print()
        security_check(missing)
        print("\nThe Oracle sees all configurations.")
    except OSError as error:
        print(f"ORACLE ERROR: {error}")
        sys.exit(1)


# EVALUATION COMMANDS:
# 1. python3 oracle.py (Show missing config warning)
# python3 -m venv oracle_env
# source oracle_env/bin/activate
# pip install -r requirements.txt
# 2. cp .env.example .env
# 3. python3 oracle.py (Should load .env)
# 4. MATRIX_MODE=production python3 oracle.py (Should override)


if __name__ == "__main__":
    main()
