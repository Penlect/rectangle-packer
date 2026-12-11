Matched benchmark comparison
============================

.. list-table::
   :header-rows: 1
   :class: benchmark-table

   * - Measurement
     - Identity
   * - Baseline library revision
     - 1824b5378c09260e85987dfdad560e60c9347f3f100c4e3e0a6522a3b37748c6
   * - Candidate library revision
     - 3cc6fbab6d8a28b74cb7a67a82b31d351f87025474d2c7c1c49574ee2bfbd160

Frozen corpus fingerprint: ``85521a70d71fad99adc7f3e968c305a7c0cf30eb07b873e83856d59da8828dff``.

Runtime ratios are candidate / baseline: values above one are slower.
Bounding-box area ratios above one mean a larger enclosing box for the same input.
Intervals resample independent inputs, not timing-loop iterations.
They do not account for systematic machine drift; repeat a comparison before
attributing a small difference to a code change.

Across 323 distinct timed inputs, the median runtime ratio is **0.1714x**.

This aggregate gives equal weight to distinct benchmark inputs; it is not an
application workload mix. No overall confidence interval is reported: fixed fixtures
and scaled variants of the same geometry are not independent population samples.
Intervals below apply within individual workload groups. Timeouts are outcome
changes, never zero-duration samples.

.. list-table::
   :header-rows: 1
   :class: benchmark-table

   * - Outcome transition
     - Jobs
   * - infeasible -> infeasible
     - 2
   * - ok -> ok
     - 322

Workload groups
===============

.. list-table::
   :header-rows: 1
   :class: benchmark-table

   * - Workload
     - Inputs
     - Runtime ratio [95% interval]
     - Median area ratio
     - Inputs >5% slower
     - Inputs with larger boxes
   * - area_aspect n=10 scale=1000
     - 8
     - 0.7488x [0.6667, 0.7993]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=20 scale=1000
     - 8
     - 0.6598x [0.4372, 0.7226]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=40 scale=1000
     - 8
     - 0.4433x [0.4031, 0.5193]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=80 scale=1000
     - 8
     - 0.1241x [0.1096, 0.1456]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=120 scale=1000
     - 8
     - 0.2011x [0.1780, 0.2176]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=160 scale=1000
     - 8
     - 0.1603x [0.1464, 0.1792]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=200 scale=1000
     - 8
     - 0.1477x [0.1367, 0.1623]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=10 scale=1000
     - 8
     - 0.5043x [0.4269, 0.7723]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=20 scale=1000
     - 8
     - 0.3954x [0.2127, 0.4977]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=40 scale=1000
     - 8
     - 0.2078x [0.1500, 0.2692]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=80 scale=1000
     - 8
     - 0.1507x [0.1390, 0.1790]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=120 scale=1000
     - 8
     - 0.1855x [0.1671, 0.1983]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=160 scale=1000
     - 8
     - 0.1532x [0.1481, 0.1571]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=200 scale=1000
     - 8
     - 0.1354x [0.1186, 0.1432]
     - 1.000000x
     - 0
     - 0
   * - uniform n=10 scale=1000
     - 8
     - 0.4461x [0.3501, 0.5053]
     - 1.000000x
     - 0
     - 0
   * - uniform n=20 scale=1000
     - 8
     - 0.1146x [0.0959, 0.1405]
     - 1.000000x
     - 0
     - 0
   * - uniform n=40 scale=1000
     - 8
     - 0.1013x [0.0967, 0.1065]
     - 1.000000x
     - 0
     - 0
   * - uniform n=80 scale=1000
     - 8
     - 0.1328x [0.1189, 0.1423]
     - 1.000000x
     - 0
     - 0
   * - uniform n=120 scale=1000
     - 8
     - 0.0778x [0.0761, 0.0789]
     - 1.000000x
     - 0
     - 0
   * - uniform n=160 scale=1000
     - 8
     - 0.0611x [0.0601, 0.0625]
     - 1.000000x
     - 0
     - 0
   * - uniform n=200 scale=1000
     - 8
     - 0.0503x [0.0495, 0.0508]
     - 1.000000x
     - 0
     - 0
   * - pathology_guardrail n=10 scale=1000000
     - 8
     - 0.3637x [0.3119, 0.4739]
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=1
     - 1
     - 0.0159x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=2
     - 1
     - 0.0155x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=4
     - 1
     - 0.0149x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=8
     - 1
     - 0.0137x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=16
     - 1
     - 0.0135x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=32
     - 1
     - 0.0136x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=64
     - 1
     - 0.0140x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=128
     - 1
     - 0.0120x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=256
     - 1
     - 0.0115x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=512
     - 1
     - 0.0133x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=1024
     - 1
     - 0.0257x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=2048
     - 1
     - 0.0497x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=4096
     - 1
     - 0.0878x
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=1
     - 2
     - 0.1419x [0.1402, 0.1436]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=4
     - 2
     - 0.1431x [0.1412, 0.1449]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=16
     - 2
     - 0.1410x [0.1391, 0.1428]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=64
     - 2
     - 0.1425x [0.1422, 0.1429]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=256
     - 2
     - 0.1436x [0.1425, 0.1448]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=1024
     - 2
     - 0.1399x [0.1390, 0.1408]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=4096
     - 2
     - 0.1446x [0.1440, 0.1453]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=16384
     - 2
     - 0.1433x [0.1414, 0.1453]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=65536
     - 2
     - 0.1429x [0.1409, 0.1449]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=262144
     - 2
     - 0.1434x [0.1410, 0.1457]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=1048576
     - 2
     - 0.1453x [0.1431, 0.1476]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=4194304
     - 2
     - 0.1447x [0.1408, 0.1487]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=16777216
     - 2
     - 0.2058x [0.1735, 0.2380]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=67108864
     - 2
     - 0.2085x [0.1787, 0.2383]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=268435456
     - 2
     - 0.2077x [0.1778, 0.2375]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=1
     - 2
     - 0.2288x [0.2191, 0.2386]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=4
     - 2
     - 0.2302x [0.2205, 0.2399]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=16
     - 2
     - 0.2302x [0.2213, 0.2390]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=64
     - 2
     - 0.2414x [0.2101, 0.2728]
     - 0.994708x
     - 0
     - 0
   * - log_uniform n=64 scale=256
     - 2
     - 0.2294x [0.2211, 0.2377]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=1024
     - 2
     - 0.2304x [0.2201, 0.2407]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=4096
     - 2
     - 0.2307x [0.2239, 0.2374]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=16384
     - 2
     - 0.2297x [0.2186, 0.2407]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=65536
     - 2
     - 0.2290x [0.2208, 0.2372]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=262144
     - 2
     - 0.2286x [0.2196, 0.2376]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=1048576
     - 2
     - 0.2302x [0.2215, 0.2389]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=4194304
     - 2
     - 0.2285x [0.2192, 0.2378]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=16777216
     - 2
     - 0.2381x [0.2346, 0.2416]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=67108864
     - 2
     - 0.2414x [0.2327, 0.2502]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=268435456
     - 2
     - 0.2433x [0.2360, 0.2506]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=1
     - 2
     - 0.1753x [0.1735, 0.1771]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=4
     - 2
     - 0.1392x [0.1239, 0.1546]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=16
     - 2
     - 0.1812x [0.1690, 0.1933]
     - 0.999731x
     - 0
     - 0
   * - uniform n=64 scale=64
     - 2
     - 0.2462x [0.1806, 0.3118]
     - 0.995838x
     - 0
     - 0
   * - uniform n=64 scale=256
     - 2
     - 0.1741x [0.1723, 0.1759]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=1024
     - 2
     - 0.1767x [0.1749, 0.1784]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=4096
     - 2
     - 0.1772x [0.1751, 0.1794]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=16384
     - 2
     - 0.1752x [0.1750, 0.1753]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=65536
     - 2
     - 0.1757x [0.1743, 0.1770]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=262144
     - 2
     - 0.1757x [0.1746, 0.1768]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=1048576
     - 2
     - 0.1756x [0.1737, 0.1775]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=4194304
     - 2
     - 0.1761x [0.1742, 0.1780]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=16777216
     - 2
     - 0.1775x [0.1748, 0.1802]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=67108864
     - 2
     - 0.1771x [0.1747, 0.1796]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=268435456
     - 2
     - 0.1767x [0.1743, 0.1790]
     - 1.000000x
     - 0
     - 0
   * - bigint_approximate n=32
     - 8
     - 0.2404x [0.2379, 0.2520]
     - 1.000000x
     - 0
     - 0
   * - bounded_exact_grid n=64
     - 1
     - 0.0912x
     - 1.000000x
     - 0
     - 0
   * - bounded_impossible n=10
     - 1
     - 1.1259x
     - —
     - 1
     - 0
   * - duplicate_tiles n=256
     - 8
     - 0.1032x [0.0203, 0.3551]
     - 1.000000x
     - 0
     - 0
   * - height_limited_sprites n=64
     - 8
     - 0.1605x [0.1491, 0.1711]
     - 1.000000x
     - 0
     - 0
   * - large_height n=2
     - 1
     - 0.3390x
     - 1.000000x
     - 0
     - 0
   * - one_unit_improvement n=4
     - 1
     - 0.7848x
     - 0.972222x
     - 0
     - 0
   * - partial_impossible n=10
     - 1
     - 0.5176x
     - —
     - 0
     - 0
   * - width_limited_sprites n=64
     - 8
     - 0.1369x [0.1323, 0.1491]
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=1
     - 1
     - 0.3689x
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=10
     - 1
     - 0.2811x
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=40
     - 1
     - 0.0748x
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=100
     - 1
     - 0.1830x
     - 1.000000x
     - 0
     - 0
   * - squares n=1
     - 1
     - 0.3700x
     - 1.000000x
     - 0
     - 0
   * - squares n=10
     - 1
     - 0.3573x
     - 1.000000x
     - 0
     - 0
   * - squares n=40
     - 1
     - 0.0725x
     - 1.000000x
     - 0
     - 0
   * - squares n=100
     - 1
     - 0.1956x
     - 1.000000x
     - 0
     - 0

Largest observed slowdowns
==========================

These are individual-input observations, not independently confirmed regressions.

.. list-table::
   :header-rows: 1
   :class: benchmark-table

   * - Workload / instance
     - Baseline
     - Candidate
     - Ratio
   * - bounded_impossible n=10 instance=0
     - 526 ns
     - 592 ns
     - 1.1259x
   * - area_aspect n=10 scale=1000 instance=3
     - 1.55 µs
     - 1.3 µs
     - 0.8379x
   * - area_aspect n=10 scale=1000 instance=1
     - 1.59 µs
     - 1.27 µs
     - 0.7993x
   * - area_aspect n=10 scale=1000 instance=0
     - 1.43 µs
     - 1.13 µs
     - 0.7865x
   * - one_unit_improvement n=4 instance=0
     - 900 ns
     - 706 ns
     - 0.7848x
   * - area_aspect n=10 scale=1000 instance=5
     - 1.53 µs
     - 1.2 µs
     - 0.7846x
   * - area_aspect n=20 scale=1000 instance=1
     - 2.9 µs
     - 2.28 µs
     - 0.7837x
   * - log_uniform n=10 scale=1000 instance=5
     - 1.43 µs
     - 1.11 µs
     - 0.7777x
   * - log_uniform n=10 scale=1000 instance=1
     - 1.75 µs
     - 1.35 µs
     - 0.7723x
   * - log_uniform n=10 scale=1000 instance=3
     - 1.83 µs
     - 1.41 µs
     - 0.7708x
   * - area_aspect n=20 scale=1000 instance=5
     - 2.99 µs
     - 2.16 µs
     - 0.7226x
   * - area_aspect n=20 scale=1000 instance=6
     - 3.99 µs
     - 2.87 µs
     - 0.7202x
   * - area_aspect n=10 scale=1000 instance=6
     - 1.72 µs
     - 1.22 µs
     - 0.7130x
   * - area_aspect n=10 scale=1000 instance=4
     - 1.67 µs
     - 1.16 µs
     - 0.6966x
   * - area_aspect n=20 scale=1000 instance=7
     - 3.34 µs
     - 2.28 µs
     - 0.6823x
   * - area_aspect n=10 scale=1000 instance=7
     - 1.86 µs
     - 1.24 µs
     - 0.6667x
   * - area_aspect n=20 scale=1000 instance=0
     - 3.16 µs
     - 2.01 µs
     - 0.6373x
   * - uniform n=10 scale=1000 instance=6
     - 6.94 µs
     - 4.19 µs
     - 0.6029x
   * - area_aspect n=40 scale=1000 instance=3
     - 10 µs
     - 5.92 µs
     - 0.5926x
   * - area_aspect n=40 scale=1000 instance=0
     - 10.7 µs
     - 5.85 µs
     - 0.5468x
