{
  "patcher": {
    "fileversion": 1,
    "appversion": {
      "major": 8,
      "minor": 6,
      "revision": 0,
      "architecture": "x64",
      "modernui": 1
    },
    "classnamespace": "box",
    "rect": [
      50.0,
      60.0,
      1060.0,
      510.0
    ],
    "openinpresentation": 1,
    "devicewidth": 728.0,
    "bgcolor": [
      0.215,
      0.225,
      0.235,
      1.0
    ],
    "boxes": [
      {
        "box": {
          "id": "input",
          "maxclass": "newobj",
          "patching_rect": [
            20,
            350,
            142,
            22
          ],
          "text": "plugin~ 1 2"
        }
      },
      {
        "box": {
          "id": "output",
          "maxclass": "newobj",
          "patching_rect": [
            20,
            430,
            142,
            22
          ],
          "text": "plugout~ 1 2"
        }
      },
      {
        "box": {
          "id": "meter0",
          "maxclass": "meter~",
          "patching_rect": [
            478,
            7,
            96,
            7
          ],
          "presentation": 1,
          "presentation_rect": [
            478,
            7,
            96,
            7
          ]
        }
      },
      {
        "box": {
          "id": "meter1",
          "maxclass": "meter~",
          "patching_rect": [
            478,
            17,
            96,
            7
          ],
          "presentation": 1,
          "presentation_rect": [
            478,
            17,
            96,
            7
          ]
        }
      },
      {
        "box": {
          "id": "ready",
          "maxclass": "newobj",
          "patching_rect": [
            200,
            350,
            142,
            22
          ],
          "text": "live.thisdevice"
        }
      },
      {
        "box": {
          "id": "defer",
          "maxclass": "newobj",
          "patching_rect": [
            380,
            335,
            142,
            22
          ],
          "text": "deferlow"
        }
      },
      {
        "box": {
          "id": "bridge",
          "maxclass": "newobj",
          "patching_rect": [
            380,
            398,
            142,
            22
          ],
          "text": "js AlphaEchoLink112.js"
        }
      },
      {
        "box": {
          "id": "heading",
          "maxclass": "comment",
          "patching_rect": [
            7,
            5,
            148,
            20
          ],
          "varname": "heading",
          "textcolor": [
            1.0,
            0.64,
            0.3,
            1.0
          ],
          "fontsize": 11.0,
          "fontface": 1,
          "text": "ALPHA ECHO   /   STUDIO",
          "presentation": 1,
          "presentation_rect": [
            7,
            5,
            148,
            20
          ]
        }
      },
      {
        "box": {
          "id": "status",
          "maxclass": "comment",
          "patching_rect": [
            5,
            143,
            244,
            20
          ],
          "varname": "status",
          "textcolor": [
            0.51,
            0.85,
            0.79,
            1.0
          ],
          "fontsize": 11.0,
          "fontface": 1,
          "text": "Waiting for Live",
          "presentation": 1,
          "presentation_rect": [
            5,
            143,
            244,
            20
          ]
        }
      },
      {
        "box": {
          "id": "link",
          "maxclass": "message",
          "patching_rect": [
            421,
            5,
            51,
            20
          ],
          "textjustification": 1,
          "text": "Link",
          "presentation": 1,
          "presentation_rect": [
            421,
            5,
            51,
            20
          ]
        }
      },
      {
        "box": {
          "id": "trigger",
          "maxclass": "newobj",
          "patching_rect": [
            200,
            388,
            142,
            22
          ],
          "text": "t b"
        }
      },
      {
        "box": {
          "id": "caption0",
          "maxclass": "comment",
          "patching_rect": [
            8,
            30,
            54,
            20
          ],
          "varname": "caption0",
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "fontsize": 11.0,
          "fontface": 1,
          "text": "Mode",
          "presentation": 1,
          "presentation_rect": [
            8,
            30,
            54,
            20
          ]
        }
      },
      {
        "box": {
          "id": "dial0",
          "maxclass": "umenu",
          "patching_rect": [
            63,
            31,
            116,
            19
          ],
          "items": [
            "Classic tape",
            ",",
            "Clean digital",
            ",",
            "Dub space",
            ",",
            "Modern stereo"
          ],
          "fontsize": 11.0,
          "varname": "dial0",
          "presentation": 1,
          "presentation_rect": [
            63,
            31,
            116,
            19
          ]
        }
      },
      {
        "box": {
          "id": "change0",
          "maxclass": "newobj",
          "patching_rect": [
            10,
            198,
            142,
            22
          ],
          "text": "prepend change 0"
        }
      },
      {
        "box": {
          "id": "caption1",
          "maxclass": "comment",
          "patching_rect": [
            188,
            30,
            54,
            20
          ],
          "varname": "caption1",
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "fontsize": 11.0,
          "fontface": 1,
          "text": "Clock",
          "presentation": 1,
          "presentation_rect": [
            188,
            30,
            54,
            20
          ]
        }
      },
      {
        "box": {
          "id": "dial1",
          "maxclass": "umenu",
          "patching_rect": [
            243,
            31,
            116,
            19
          ],
          "items": [
            "Free",
            ",",
            "BPM sync"
          ],
          "fontsize": 11.0,
          "varname": "dial1",
          "presentation": 1,
          "presentation_rect": [
            243,
            31,
            116,
            19
          ]
        }
      },
      {
        "box": {
          "id": "change1",
          "maxclass": "newobj",
          "patching_rect": [
            155,
            198,
            142,
            22
          ],
          "text": "prepend change 1"
        }
      },
      {
        "box": {
          "id": "caption2",
          "maxclass": "comment",
          "patching_rect": [
            368,
            30,
            54,
            20
          ],
          "varname": "caption2",
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "fontsize": 11.0,
          "fontface": 1,
          "text": "Division",
          "presentation": 1,
          "presentation_rect": [
            368,
            30,
            54,
            20
          ]
        }
      },
      {
        "box": {
          "id": "dial2",
          "maxclass": "umenu",
          "patching_rect": [
            423,
            31,
            116,
            19
          ],
          "items": [
            "1/16",
            ",",
            "1/8 triplet",
            ",",
            "1/8",
            ",",
            "1/8 dotted",
            ",",
            "1/4",
            ",",
            "1/4 dotted",
            ",",
            "1/2",
            ",",
            "1 bar (4/4)"
          ],
          "fontsize": 11.0,
          "varname": "dial2",
          "presentation": 1,
          "presentation_rect": [
            423,
            31,
            116,
            19
          ]
        }
      },
      {
        "box": {
          "id": "change2",
          "maxclass": "newobj",
          "patching_rect": [
            300,
            198,
            142,
            22
          ],
          "text": "prepend change 2"
        }
      },
      {
        "box": {
          "id": "caption3",
          "maxclass": "comment",
          "patching_rect": [
            548,
            30,
            54,
            20
          ],
          "varname": "caption3",
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "fontsize": 11.0,
          "fontface": 1,
          "text": "Routing",
          "presentation": 1,
          "presentation_rect": [
            548,
            30,
            54,
            20
          ]
        }
      },
      {
        "box": {
          "id": "dial3",
          "maxclass": "umenu",
          "patching_rect": [
            603,
            31,
            116,
            19
          ],
          "items": [
            "Normal",
            ",",
            "Ping-pong"
          ],
          "fontsize": 11.0,
          "varname": "dial3",
          "presentation": 1,
          "presentation_rect": [
            603,
            31,
            116,
            19
          ]
        }
      },
      {
        "box": {
          "id": "change3",
          "maxclass": "newobj",
          "patching_rect": [
            445,
            198,
            142,
            22
          ],
          "text": "prepend change 3"
        }
      },
      {
        "box": {
          "id": "dial4",
          "maxclass": "live.dial",
          "patching_rect": [
            5,
            55,
            68,
            84
          ],
          "parameter_enable": 1,
          "varname": "dial4",
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Studio Time",
              "parameter_shortname": "Time",
              "parameter_mmin": 5.0,
              "parameter_mmax": 2000.0,
              "parameter_type": 1,
              "parameter_unitstyle": 2,
              "parameter_invisible": 2,
              "parameter_initial_enable": 0
            }
          },
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activeneedlecolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activefgdialcolor": [
            1.0,
            0.64,
            0.3,
            1.0
          ],
          "appearance": 0,
          "fontsize": 11.0,
          "presentation": 1,
          "presentation_rect": [
            5,
            55,
            68,
            84
          ]
        }
      },
      {
        "box": {
          "id": "change4",
          "maxclass": "newobj",
          "patching_rect": [
            590,
            198,
            142,
            22
          ],
          "text": "prepend change 4"
        }
      },
      {
        "box": {
          "id": "dial5",
          "maxclass": "live.dial",
          "patching_rect": [
            77,
            55,
            68,
            84
          ],
          "parameter_enable": 1,
          "varname": "dial5",
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Studio Feedback",
              "parameter_shortname": "Feedback",
              "parameter_mmin": 0.0,
              "parameter_mmax": 95.0,
              "parameter_type": 1,
              "parameter_unitstyle": 5,
              "parameter_invisible": 2,
              "parameter_initial_enable": 0
            }
          },
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activeneedlecolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activefgdialcolor": [
            1.0,
            0.64,
            0.3,
            1.0
          ],
          "appearance": 0,
          "fontsize": 11.0,
          "presentation": 1,
          "presentation_rect": [
            77,
            55,
            68,
            84
          ]
        }
      },
      {
        "box": {
          "id": "change5",
          "maxclass": "newobj",
          "patching_rect": [
            735,
            198,
            142,
            22
          ],
          "text": "prepend change 5"
        }
      },
      {
        "box": {
          "id": "dial6",
          "maxclass": "live.dial",
          "patching_rect": [
            149,
            55,
            68,
            84
          ],
          "parameter_enable": 1,
          "varname": "dial6",
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Studio Mix",
              "parameter_shortname": "Mix",
              "parameter_mmin": 0.0,
              "parameter_mmax": 100.0,
              "parameter_type": 1,
              "parameter_unitstyle": 5,
              "parameter_invisible": 2,
              "parameter_initial_enable": 0
            }
          },
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activeneedlecolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activefgdialcolor": [
            1.0,
            0.64,
            0.3,
            1.0
          ],
          "appearance": 0,
          "fontsize": 11.0,
          "presentation": 1,
          "presentation_rect": [
            149,
            55,
            68,
            84
          ]
        }
      },
      {
        "box": {
          "id": "change6",
          "maxclass": "newobj",
          "patching_rect": [
            880,
            198,
            142,
            22
          ],
          "text": "prepend change 6"
        }
      },
      {
        "box": {
          "id": "dial7",
          "maxclass": "live.dial",
          "patching_rect": [
            221,
            55,
            68,
            84
          ],
          "parameter_enable": 1,
          "varname": "dial7",
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Studio Low cut",
              "parameter_shortname": "Low cut",
              "parameter_mmin": 20.0,
              "parameter_mmax": 1800.0,
              "parameter_type": 1,
              "parameter_unitstyle": 3,
              "parameter_invisible": 2,
              "parameter_initial_enable": 0
            }
          },
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activeneedlecolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activefgdialcolor": [
            0.51,
            0.85,
            0.79,
            1.0
          ],
          "appearance": 0,
          "fontsize": 11.0,
          "presentation": 1,
          "presentation_rect": [
            221,
            55,
            68,
            84
          ]
        }
      },
      {
        "box": {
          "id": "change7",
          "maxclass": "newobj",
          "patching_rect": [
            10,
            248,
            142,
            22
          ],
          "text": "prepend change 7"
        }
      },
      {
        "box": {
          "id": "dial8",
          "maxclass": "live.dial",
          "patching_rect": [
            293,
            55,
            68,
            84
          ],
          "parameter_enable": 1,
          "varname": "dial8",
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Studio High cut",
              "parameter_shortname": "High cut",
              "parameter_mmin": 2000.0,
              "parameter_mmax": 20000.0,
              "parameter_type": 1,
              "parameter_unitstyle": 3,
              "parameter_invisible": 2,
              "parameter_initial_enable": 0
            }
          },
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activeneedlecolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activefgdialcolor": [
            0.51,
            0.85,
            0.79,
            1.0
          ],
          "appearance": 0,
          "fontsize": 11.0,
          "presentation": 1,
          "presentation_rect": [
            293,
            55,
            68,
            84
          ]
        }
      },
      {
        "box": {
          "id": "change8",
          "maxclass": "newobj",
          "patching_rect": [
            155,
            248,
            142,
            22
          ],
          "text": "prepend change 8"
        }
      },
      {
        "box": {
          "id": "dial9",
          "maxclass": "live.dial",
          "patching_rect": [
            365,
            55,
            68,
            84
          ],
          "parameter_enable": 1,
          "varname": "dial9",
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Studio Drive",
              "parameter_shortname": "Drive",
              "parameter_mmin": 0.0,
              "parameter_mmax": 100.0,
              "parameter_type": 1,
              "parameter_unitstyle": 5,
              "parameter_invisible": 2,
              "parameter_initial_enable": 0
            }
          },
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activeneedlecolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activefgdialcolor": [
            1.0,
            0.64,
            0.3,
            1.0
          ],
          "appearance": 0,
          "fontsize": 11.0,
          "presentation": 1,
          "presentation_rect": [
            365,
            55,
            68,
            84
          ]
        }
      },
      {
        "box": {
          "id": "change9",
          "maxclass": "newobj",
          "patching_rect": [
            300,
            248,
            142,
            22
          ],
          "text": "prepend change 9"
        }
      },
      {
        "box": {
          "id": "dial10",
          "maxclass": "live.dial",
          "patching_rect": [
            437,
            55,
            68,
            84
          ],
          "parameter_enable": 1,
          "varname": "dial10",
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Studio Wow",
              "parameter_shortname": "Wow",
              "parameter_mmin": 0.0,
              "parameter_mmax": 100.0,
              "parameter_type": 1,
              "parameter_unitstyle": 5,
              "parameter_invisible": 2,
              "parameter_initial_enable": 0
            }
          },
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activeneedlecolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activefgdialcolor": [
            1.0,
            0.64,
            0.3,
            1.0
          ],
          "appearance": 0,
          "fontsize": 11.0,
          "presentation": 1,
          "presentation_rect": [
            437,
            55,
            68,
            84
          ]
        }
      },
      {
        "box": {
          "id": "change10",
          "maxclass": "newobj",
          "patching_rect": [
            445,
            248,
            142,
            22
          ],
          "text": "prepend change 10"
        }
      },
      {
        "box": {
          "id": "dial11",
          "maxclass": "live.dial",
          "patching_rect": [
            509,
            55,
            68,
            84
          ],
          "parameter_enable": 1,
          "varname": "dial11",
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Studio Flutter",
              "parameter_shortname": "Flutter",
              "parameter_mmin": 0.0,
              "parameter_mmax": 100.0,
              "parameter_type": 1,
              "parameter_unitstyle": 5,
              "parameter_invisible": 2,
              "parameter_initial_enable": 0
            }
          },
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activeneedlecolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activefgdialcolor": [
            1.0,
            0.64,
            0.3,
            1.0
          ],
          "appearance": 0,
          "fontsize": 11.0,
          "presentation": 1,
          "presentation_rect": [
            509,
            55,
            68,
            84
          ]
        }
      },
      {
        "box": {
          "id": "change11",
          "maxclass": "newobj",
          "patching_rect": [
            590,
            248,
            142,
            22
          ],
          "text": "prepend change 11"
        }
      },
      {
        "box": {
          "id": "dial12",
          "maxclass": "live.dial",
          "patching_rect": [
            581,
            55,
            68,
            84
          ],
          "parameter_enable": 1,
          "varname": "dial12",
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Studio Width",
              "parameter_shortname": "Width",
              "parameter_mmin": 0.0,
              "parameter_mmax": 100.0,
              "parameter_type": 1,
              "parameter_unitstyle": 5,
              "parameter_invisible": 2,
              "parameter_initial_enable": 0
            }
          },
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activeneedlecolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activefgdialcolor": [
            0.51,
            0.85,
            0.79,
            1.0
          ],
          "appearance": 0,
          "fontsize": 11.0,
          "presentation": 1,
          "presentation_rect": [
            581,
            55,
            68,
            84
          ]
        }
      },
      {
        "box": {
          "id": "change12",
          "maxclass": "newobj",
          "patching_rect": [
            735,
            248,
            142,
            22
          ],
          "text": "prepend change 12"
        }
      },
      {
        "box": {
          "id": "dial13",
          "maxclass": "live.dial",
          "patching_rect": [
            653,
            55,
            68,
            84
          ],
          "parameter_enable": 1,
          "varname": "dial13",
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Studio Output",
              "parameter_shortname": "Output",
              "parameter_mmin": -36.0,
              "parameter_mmax": 12.0,
              "parameter_type": 0,
              "parameter_unitstyle": 4,
              "parameter_invisible": 2,
              "parameter_initial_enable": 0
            }
          },
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activeneedlecolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "activefgdialcolor": [
            1.0,
            0.64,
            0.3,
            1.0
          ],
          "appearance": 0,
          "fontsize": 11.0,
          "presentation": 1,
          "presentation_rect": [
            653,
            55,
            68,
            84
          ]
        }
      },
      {
        "box": {
          "id": "change13",
          "maxclass": "newobj",
          "patching_rect": [
            880,
            248,
            142,
            22
          ],
          "text": "prepend change 13"
        }
      },
      {
        "box": {
          "id": "factory",
          "maxclass": "umenu",
          "patching_rect": [
            158,
            5,
            138,
            20
          ],
          "items": [
            "Factory presets",
            ",",
            "Amber reel",
            ",",
            "Glass quarter",
            ",",
            "Kingston dusk",
            ",",
            "Wide field"
          ],
          "varname": "factory",
          "fontsize": 11.0,
          "presentation": 1,
          "presentation_rect": [
            158,
            5,
            138,
            20
          ]
        }
      },
      {
        "box": {
          "id": "loadfactory",
          "maxclass": "newobj",
          "patching_rect": [
            540,
            350,
            142,
            22
          ],
          "text": "prepend factory"
        }
      },
      {
        "box": {
          "id": "readlink",
          "maxclass": "message",
          "patching_rect": [
            302,
            5,
            55,
            20
          ],
          "text": "Open",
          "presentation": 1,
          "presentation_rect": [
            302,
            5,
            55,
            20
          ]
        }
      },
      {
        "box": {
          "id": "readlinkbang",
          "maxclass": "newobj",
          "patching_rect": [
            540,
            390,
            142,
            22
          ],
          "text": "t b"
        }
      },
      {
        "box": {
          "id": "readlinkfile",
          "maxclass": "newobj",
          "patching_rect": [
            540,
            420,
            142,
            22
          ],
          "text": "opendialog"
        }
      },
      {
        "box": {
          "id": "readlinkmsg",
          "maxclass": "newobj",
          "patching_rect": [
            540,
            450,
            142,
            22
          ],
          "text": "prepend readlink"
        }
      },
      {
        "box": {
          "id": "writelink",
          "maxclass": "message",
          "patching_rect": [
            361,
            5,
            55,
            20
          ],
          "text": "Save as",
          "presentation": 1,
          "presentation_rect": [
            361,
            5,
            55,
            20
          ]
        }
      },
      {
        "box": {
          "id": "writelinkbang",
          "maxclass": "newobj",
          "patching_rect": [
            710,
            390,
            142,
            22
          ],
          "text": "t b"
        }
      },
      {
        "box": {
          "id": "writelinkfile",
          "maxclass": "newobj",
          "patching_rect": [
            710,
            420,
            142,
            22
          ],
          "text": "savedialog"
        }
      },
      {
        "box": {
          "id": "writelinkmsg",
          "maxclass": "newobj",
          "patching_rect": [
            710,
            450,
            142,
            22
          ],
          "text": "prepend writelink"
        }
      },
      {
        "box": {
          "id": "peak0",
          "maxclass": "newobj",
          "patching_rect": [
            750,
            350,
            142,
            22
          ],
          "text": "peakamp~ 50"
        }
      },
      {
        "box": {
          "id": "trace0",
          "maxclass": "multislider",
          "patching_rect": [
            581,
            4,
            134,
            11
          ],
          "setstyle": 3,
          "setminmax": [
            0.0,
            1.0
          ],
          "slidercolor": [
            1.0,
            0.64,
            0.3,
            1.0
          ],
          "bgcolor": [
            0.11,
            0.12,
            0.13,
            1.0
          ],
          "ignoreclick": 1,
          "presentation": 1,
          "presentation_rect": [
            581,
            4,
            134,
            11
          ]
        }
      },
      {
        "box": {
          "id": "peak1",
          "maxclass": "newobj",
          "patching_rect": [
            750,
            380,
            142,
            22
          ],
          "text": "peakamp~ 50"
        }
      },
      {
        "box": {
          "id": "trace1",
          "maxclass": "multislider",
          "patching_rect": [
            581,
            16,
            134,
            11
          ],
          "setstyle": 3,
          "setminmax": [
            0.0,
            1.0
          ],
          "slidercolor": [
            0.51,
            0.85,
            0.79,
            1.0
          ],
          "bgcolor": [
            0.11,
            0.12,
            0.13,
            1.0
          ],
          "ignoreclick": 1,
          "presentation": 1,
          "presentation_rect": [
            581,
            16,
            134,
            11
          ]
        }
      },
      {
        "box": {
          "id": "info",
          "maxclass": "comment",
          "patching_rect": [
            253,
            143,
            455,
            20
          ],
          "varname": "info",
          "textcolor": [
            0.94,
            0.94,
            0.93,
            1.0
          ],
          "fontsize": 11.0,
          "fontface": 1,
          "text": "Free uses Time   /   Sync uses Division   /   Modern stereo uses Width",
          "presentation": 1,
          "presentation_rect": [
            253,
            143,
            455,
            20
          ]
        }
      }
    ],
    "lines": [
      {
        "patchline": {
          "source": [
            "input",
            0
          ],
          "destination": [
            "output",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "input",
            0
          ],
          "destination": [
            "meter0",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "input",
            1
          ],
          "destination": [
            "output",
            1
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "input",
            1
          ],
          "destination": [
            "meter1",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "ready",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "defer",
            0
          ],
          "destination": [
            "bridge",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "link",
            0
          ],
          "destination": [
            "trigger",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "trigger",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial0",
            0
          ],
          "destination": [
            "change0",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change0",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial1",
            0
          ],
          "destination": [
            "change1",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change1",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial2",
            0
          ],
          "destination": [
            "change2",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change2",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial3",
            0
          ],
          "destination": [
            "change3",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change3",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial4",
            0
          ],
          "destination": [
            "change4",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change4",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial5",
            0
          ],
          "destination": [
            "change5",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change5",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial6",
            0
          ],
          "destination": [
            "change6",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change6",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial7",
            0
          ],
          "destination": [
            "change7",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change7",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial8",
            0
          ],
          "destination": [
            "change8",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change8",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial9",
            0
          ],
          "destination": [
            "change9",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change9",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial10",
            0
          ],
          "destination": [
            "change10",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change10",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial11",
            0
          ],
          "destination": [
            "change11",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change11",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial12",
            0
          ],
          "destination": [
            "change12",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change12",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "dial13",
            0
          ],
          "destination": [
            "change13",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "change13",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "factory",
            0
          ],
          "destination": [
            "loadfactory",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loadfactory",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "readlink",
            0
          ],
          "destination": [
            "readlinkbang",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "readlinkbang",
            0
          ],
          "destination": [
            "readlinkfile",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "readlinkfile",
            0
          ],
          "destination": [
            "readlinkmsg",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "readlinkmsg",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "writelink",
            0
          ],
          "destination": [
            "writelinkbang",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "writelinkbang",
            0
          ],
          "destination": [
            "writelinkfile",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "writelinkfile",
            0
          ],
          "destination": [
            "writelinkmsg",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "writelinkmsg",
            0
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "input",
            0
          ],
          "destination": [
            "peak0",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "peak0",
            0
          ],
          "destination": [
            "trace0",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "input",
            1
          ],
          "destination": [
            "peak1",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "peak1",
            0
          ],
          "destination": [
            "trace1",
            0
          ]
        }
      }
    ],
    "parameters": {
      "dial4": [
        "Studio Time",
        "Time",
        0
      ],
      "dial5": [
        "Studio Feedback",
        "Feedback",
        0
      ],
      "dial6": [
        "Studio Mix",
        "Mix",
        0
      ],
      "dial7": [
        "Studio Low cut",
        "Low cut",
        0
      ],
      "dial8": [
        "Studio High cut",
        "High cut",
        0
      ],
      "dial9": [
        "Studio Drive",
        "Drive",
        0
      ],
      "dial10": [
        "Studio Wow",
        "Wow",
        0
      ],
      "dial11": [
        "Studio Flutter",
        "Flutter",
        0
      ],
      "dial12": [
        "Studio Width",
        "Width",
        0
      ],
      "dial13": [
        "Studio Output",
        "Output",
        0
      ]
    },
    "dependency_cache": [
      {
        "name": "AlphaEchoLink112.js",
        "type": "TEXT",
        "implicit": 1,
        "patcherrelativepath": "."
      }
    ],
    "autosave": 0
  }
}
