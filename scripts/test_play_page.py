#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

The game must show its menu. After clicking 'Start', the board must be shown.
Then, four marbles are placed at the lowest layer and one on top of these.
After pressing Escape, the menu must be shown again.
"""
import sys
import time

import cv2
import numpy
from playwright.sync_api import sync_playwright

TIMEOUT_SECS = 60
MAX_DIFFERENCE = 0.02


def find_holes(shot):
    """Get the centers of the holes in the menu, from top to bottom."""
    picture = cv2.imread("sprite_hole.png", cv2.IMREAD_UNCHANGED)
    mask = (picture[:, :, 3] > 250).astype(numpy.uint8)
    differences = cv2.matchTemplate(shot, picture[:, :, :3],
                                    cv2.TM_SQDIFF_NORMED, mask=mask)
    centers = []
    for y, x in zip(*numpy.nonzero(differences < MAX_DIFFERENCE)):
        if all(abs(x - a) + abs(y - b) > 20 for a, b in centers):
            centers.append((int(x), int(y)))
    return [(x + picture.shape[1] // 2, y + picture.shape[0] // 2)
            for x, y in centers]


def find_board(shot):
    """Get the left, top and size of the board, None if it is not there.

    The edges of the holes are the only things that are black.
    """
    ys, xs = numpy.nonzero(shot.max(axis=2) < 6)
    if len(xs) < 1000:
        return None
    left, top = int(xs.min()), int(ys.min())
    width, height = int(xs.max()) - left, int(ys.max()) - top
    return (left, top, width) if abs(width - height) < 5 else None


def main():
    url = sys.argv[1]
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1280, "height": 1200})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.goto(url)
        frame = page.locator("iframe")

        def screenshot():
            data = numpy.frombuffer(frame.screenshot(), numpy.uint8)
            return cv2.imdecode(data, cv2.IMREAD_COLOR)

        def wait_for(what, read, is_good):
            print(f"Waiting for {what}")
            deadline = time.time() + TIMEOUT_SECS
            value = read(screenshot())
            while time.time() < deadline and not is_good(value):
                time.sleep(0.1)
                value = read(screenshot())
            assert is_good(value), f"No {what}, but {value}"
            print(f"  {value}")
            return value

        def click(x, y):
            frame.click(position={"x": x, "y": y})

        # One menu item may have marbles, if the mouse is above it
        holes = wait_for("the menu", find_holes, lambda v: len(v) >= 4)
        assert not errors, errors
        print("Clicking 'Start'")
        click(frame.bounding_box()["width"] / 2, holes[0][1])
        left, top, size = wait_for("the board", find_board,
                                   lambda board: board is not None)
        marble = size / 4

        def place(layer, x, y, player):
            center_x = left + (x + 0.5 + 0.5 * layer) * marble
            center_y = top + (y + 0.5 + 0.5 * layer) * marble
            click(center_x, center_y)

            def read_edge(shot):
                return shot[int(center_y),
                            int(center_x + 0.45 * marble)].tolist()

            channel = 2 if player == "red" else 0
            wait_for(f"a {player} marble at {layer}, {x}, {y}", read_edge,
                     lambda color: color[channel] > 180
                     and color[2 - channel] < 30)

        place(0, 0, 0, "red")
        place(0, 1, 0, "blue")
        place(0, 0, 1, "red")
        place(0, 1, 1, "blue")
        place(1, 0, 0, "red")
        assert not errors, errors
        page.keyboard.press("Escape")
        wait_for("the menu", find_holes, lambda v: len(v) >= 4)
        assert not errors, errors
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()
