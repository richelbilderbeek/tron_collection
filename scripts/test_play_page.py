#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

The game must show its menu. After clicking on Classic Tron and calibrating
two players, the game must start, in which the first player must leave a trail
and turn when pressing a key. After pressing Escape twice, the menu
of Classic Tron must be shown again.
"""
import sys
import time

import cv2
import numpy
from playwright.sync_api import sync_playwright

TIMEOUT_SECS = 120
# The colors at the keys 1 and 5, as blue, green and red
FIRST_COLOR = (255, 255, 0)
SECOND_COLOR = (255, 0, 39)
MAX_DIFFERENCE = 0.1


def find_picture(shot, name, size=None):
    """Get the center of a picture, None if it is not there."""
    picture = cv2.imread(f"pics/{name}.png")
    if size:
        picture = cv2.resize(picture, (size, size),
                             interpolation=cv2.INTER_NEAREST)
    differences = cv2.matchTemplate(shot, picture, cv2.TM_SQDIFF_NORMED)
    difference, _, place, _ = cv2.minMaxLoc(differences)
    if difference > MAX_DIFFERENCE:
        return None
    return (place[0] + picture.shape[1] // 2, place[1] + picture.shape[0] // 2)


def get_trail_size(shot, color):
    """Get the width and height of the area that has a trail of this color."""
    is_trail = (numpy.abs(shot.astype(int) - color).max(axis=2) < 3)
    ys, xs = numpy.nonzero(is_trail)
    if len(ys) == 0:
        return (0, 0)
    return (int(xs.max() - xs.min()) + 1, int(ys.max() - ys.min()) + 1)


def main():
    url = sys.argv[1]
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1600, "height": 1200})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.goto(url)
        frame = page.locator("iframe")

        def screenshot():
            data = numpy.frombuffer(frame.screenshot(), numpy.uint8)
            return cv2.imdecode(data, cv2.IMREAD_COLOR)

        def wait_for(what, read, is_good=lambda value: value is not None):
            print(f"Waiting for {what}")
            deadline = time.time() + TIMEOUT_SECS
            value = read(screenshot())
            while time.time() < deadline and not is_good(value):
                time.sleep(0.05)
                value = read(screenshot())
            if not is_good(value):
                frame.screenshot(path="play_page.png")
            assert is_good(value), f"No {what}, but {value}"
            print(f"  {value}")
            return value

        def click(place):
            frame.click(position={"x": place[0], "y": place[1]})

        click(wait_for("the menu",
                       lambda shot: find_picture(shot, "classic_tron")))
        assert not errors, errors
        harmful = wait_for(
            "the menu of Classic Tron",
            lambda shot: find_picture(shot, "own_color_harmful", 64))
        print("Clicking 'Calibrate', which is below the pictures")
        time.sleep(0.5)
        click((harmful[0], harmful[1] + 56))
        for key in ("a", "d", "1", "j", "l", "5"):
            time.sleep(1)
            page.keyboard.press(key)
        time.sleep(1)
        print("Pressing 'Start', which has the focus")
        page.keyboard.press("Space")
        wait_for("the trail of the first player, to the right",
                 lambda shot: get_trail_size(shot, FIRST_COLOR),
                 lambda size: size[0] > 10)
        page.keyboard.press("d")
        wait_for("the trail of the first player, after a turn",
                 lambda shot: get_trail_size(shot, FIRST_COLOR),
                 lambda size: size[1] > 20)
        wait_for("the trail of the second player",
                 lambda shot: get_trail_size(shot, SECOND_COLOR),
                 lambda size: size[0] > 10)
        assert not errors, errors
        page.keyboard.press("Escape")
        wait_for("the game being closed",
                 lambda shot: get_trail_size(shot, FIRST_COLOR),
                 lambda size: size[0] < 20)
        time.sleep(1.5)
        page.keyboard.press("Escape")
        wait_for("the menu of Classic Tron",
                 lambda shot: find_picture(shot, "own_color_harmful", 64))
        assert not errors, errors
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()
