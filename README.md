

# Krono

A lightweight, CLI-based multitool focused entirely on time tracking and management.

---

## Features

* **Stopwatch:** Quick and easy time tracking right from your terminal.
* **Countdown Timer:** Precise countdowns with flexible, smart time formatting.

---

## Usage

Once installed, you can run `krono` globally with the following commands:

### Start the Stopwatch

Starts a standard stopwatch counting upwards.

```bash
krono start

```

### Start a Countdown

Starts a countdown timer. The parser is smart—you don't need to pad single digits with leading zeros.

```bash
krono -c [MM:SS]

```

*Example:* `krono -c 9:41` works perfectly (no need for `09:41`).

---

## Installation

Get up and running in a few simple commands:

1. **Clone the repository:**
```bash
git clone https://github.com/YOUR_USERNAME/krono.git
cd krono

```


2. **Make the installer executable:**
```bash
sudo chmod +x install.sh

```


3. **Run the installation script:**
```bash
./install.sh

```
