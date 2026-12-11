# Bonus feature input and behavior

The original input format remains valid without changes. To enable bonus features,
append this section after all original car records:

```text
BONUS
VIP_COUNT <count>
<CID>
...
COMBO_COUNT <count>
<CID>
...
RESCUE_BAYS <count>
<speed_km_per_timestep> ...
REMOTE_COUNT <count>
<CID> <distance_km>
...
```

All four labeled entries are required when `BONUS` is present. Use zero counts for
unused features. Each car ID must refer to an original car record, and IDs may occur
only once within each feature list. A remote request requires `VT = PT`, a positive
distance, and at least one rescue bay. A car cannot be both COMBO and remote; it may
be VIP and COMBO. VIP status does not change FIFO ordering in RMOT; VIP priority
applies to diagnosis and repair waiting stages.

## VIP

VIP cars still follow the ordinary appointment and diagnosis rules. Dedicated VIP
waiting lists exist for diagnosis and each normal repair type. A VIP is selected
before a non-VIP car at the same stage; within the VIP list, the longest-waiting
car is selected first. Equal wait-entry times retain insertion order, which is
deterministic from the simulation's arrival/transition order. The same rule applies
to VIP COMBO requests.

## COMBO

A COMBO car is diagnosed normally, then receives exactly one COMBO service. Its
duration is generated at diagnosis using the existing 1-8 timestep duration range.
It starts only when one mechanical and one electrical bay are both available in
the same assignment stage. Both bays stay occupied for the full duration and are
released together. COMBO requests are considered before ordinary non-VIP mechanical
and electrical assignments when a bay pair is available. COMBO cars are not included
in the SS/FS wait comparison because their single service has no sequence choice.

## Mobile rescue

Remote cars enter RMOT at their request timestep and do not enter diagnosis or the
normal repair pipeline. Remote requests are served FIFO by the first free rescue
bay. Distances are integer kilometres; speeds are integer kilometres per timestep.
Outbound travel takes `ceil(distance_km / speed_km_per_timestep)` timesteps. The car
is marked finished on arrival; the rescue bay remains occupied for an equally long
return trip before it becomes free.

For remote cars, `TW` is the time waiting in RMOT. Outbound travel is reported
separately in the bonus statistics and is not included in ordinary service time
`TS`. Rescue-bay utilization includes both outbound and return travel.
Per-remote-car output includes distance, RMOT waiting time, outbound travel time, and
the finish timestep (`FT`).
