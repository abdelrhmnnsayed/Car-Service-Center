# Input file formats

The program asks for one input filename. Use a regular simulation file for normal
cars, including VIP and COMBO cars. Use a separate remote file to run a rescue-only
simulation. The first token identifies a remote file; there is no need to change
the program mode or supply another file.

## Regular car service center

The configuration at the top is unchanged:

```text
N_DU N_MU N_EU N_WU
WASH_CAPACITY
CANCEL_PROBABILITY RESCHEDULE_PROBABILITY
CAR_COUNT
```

Each car is then one line:

```text
VT CID PT DD [VIP COMPO]
```

The optional fields are integers `0` or `1`, in this order. `VIP` marks a priority
customer; `COMPO` requests one synchronized COMBO mechanical/electrical repair. If
omitted, both default to `0`, so the original input files continue to work unchanged.

Example:

```text
2 1 1 1
3
10 5
3
1 301 1 4 1 0
2 302 2 3 0 1
3 303 3 5
```

Here, car 301 is VIP, car 302 requests COMBO service, and car 303 is an ordinary
car using the original four-field record.

## Remote rescue simulation

Remote rescue runs separately from the regular car center. Put `Rescue` as the
first token in the selected input file:

```text
Rescue
RESCUE_BAY_COUNT
SPEED_1 SPEED_2 ... SPEED_N
REQUEST_COUNT
REQUEST_TIME CID DISTANCE_KM
...
```

Speeds are kilometres per simulation timestep. Use one positive integer speed per
rescue bay. Request times and car IDs must be non-negative; distances must be
positive. The program sets each remote car's `VT` and `PT` to its request time.
Requests wait FIFO for a rescue bay. Outbound travel takes
`ceil(DISTANCE_KM / SPEED)` timesteps. The car is marked finished when the rescue
bay reaches it; that bay stays occupied for the equal-duration return trip.

Example:

```text
Rescue
2
10 20
3
1 401 15
2 402 50
2 403 25
```

This defines two rescue bays (10 and 20 km/timestep) and three requests. Request
401 is made at timestep 1 and is 15 km away.

Both formats produce the regular output report. Remote output also reports each
request's distance, RMOT waiting time, outbound travel time, and finish timestep.
The original statistics define remote `TW` as time spent waiting in RMOT; travel is
reported separately and is not included in `TS`.
