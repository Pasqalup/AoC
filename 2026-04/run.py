import serial


PORT = "/dev/cu.usbmodem5D558F06E25E2"
BAUD_RATE = 115200


def main():
    total = 0
    with serial.Serial(PORT, BAUD_RATE, timeout=1) as uart:
        with open("input.txt", "r") as file:
            lines = file.readlines()
            for line_number, line in enumerate(lines, start=1):
                uart.write(line.rstrip("\r\n").encode("utf-8") + b"\r\n")
                uart.flush()

                while True:
                    response = uart.readline()
                    if not response:
                        raise TimeoutError("Timed out waiting for firmware response")

                    text = response.decode("utf-8", errors="replace").rstrip("\r\n")
                    if text.startswith("Minimum replacement length:"):
                        total += int(text.partition(":")[2].strip())
                        break

                print(f"\rProgress: {line_number}/{len(lines)} lines", end="", flush=True)

    print(f"\rProgress: {len(lines)}/{len(lines)} lines complete")
    print(total)


if __name__ == "__main__":
    main()
