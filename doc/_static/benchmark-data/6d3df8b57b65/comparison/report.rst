Matched benchmark comparison
============================

.. list-table::
   :header-rows: 1
   :class: benchmark-table

   * - Measurement
     - Identity
   * - Baseline library revision
     - 7fb72c8d36cd192cf5e06bb555f433bbebacec3b8744cf57f2a3da867f8ef4df
   * - Candidate library revision
     - 1481300dda0ccf5f105c9d6be521f250165b0e1b42cde1c1b513852572b61ab6

Frozen corpus fingerprint: ``85521a70d71fad99adc7f3e968c305a7c0cf30eb07b873e83856d59da8828dff``.

Runtime ratios are candidate / baseline: values above one are slower.
Bounding-box area ratios above one mean a larger enclosing box for the same input.
Intervals resample independent inputs, not timing-loop iterations.
They do not account for systematic machine drift; repeat a comparison before
attributing a small difference to a code change.

Across 323 distinct timed inputs, the median runtime ratio is **0.1724x**.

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
     - 0.7844x [0.6466, 0.8128]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=20 scale=1000
     - 8
     - 0.6846x [0.4245, 0.7556]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=40 scale=1000
     - 8
     - 0.4379x [0.4110, 0.5338]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=80 scale=1000
     - 8
     - 0.1290x [0.1118, 0.1440]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=120 scale=1000
     - 8
     - 0.1999x [0.1757, 0.2192]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=160 scale=1000
     - 8
     - 0.1593x [0.1461, 0.1796]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=200 scale=1000
     - 8
     - 0.1484x [0.1380, 0.1640]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=10 scale=1000
     - 8
     - 0.5137x [0.4297, 0.7758]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=20 scale=1000
     - 8
     - 0.3933x [0.2104, 0.5263]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=40 scale=1000
     - 8
     - 0.2159x [0.1558, 0.2597]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=80 scale=1000
     - 8
     - 0.1562x [0.1395, 0.1783]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=120 scale=1000
     - 8
     - 0.1833x [0.1662, 0.1958]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=160 scale=1000
     - 8
     - 0.1520x [0.1480, 0.1581]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=200 scale=1000
     - 8
     - 0.1347x [0.1183, 0.1459]
     - 1.000000x
     - 0
     - 0
   * - uniform n=10 scale=1000
     - 8
     - 0.4422x [0.3476, 0.4968]
     - 1.000000x
     - 0
     - 0
   * - uniform n=20 scale=1000
     - 8
     - 0.1160x [0.0951, 0.1444]
     - 1.000000x
     - 0
     - 0
   * - uniform n=40 scale=1000
     - 8
     - 0.1015x [0.0967, 0.1082]
     - 1.000000x
     - 0
     - 0
   * - uniform n=80 scale=1000
     - 8
     - 0.1343x [0.1207, 0.1435]
     - 1.000000x
     - 0
     - 0
   * - uniform n=120 scale=1000
     - 8
     - 0.0782x [0.0770, 0.0800]
     - 1.000000x
     - 0
     - 0
   * - uniform n=160 scale=1000
     - 8
     - 0.0619x [0.0607, 0.0636]
     - 1.000000x
     - 0
     - 0
   * - uniform n=200 scale=1000
     - 8
     - 0.0508x [0.0502, 0.0518]
     - 1.000000x
     - 0
     - 0
   * - pathology_guardrail n=10 scale=1000000
     - 8
     - 0.3576x [0.3060, 0.4486]
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=1
     - 1
     - 0.0150x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=2
     - 1
     - 0.0150x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=4
     - 1
     - 0.0153x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=8
     - 1
     - 0.0136x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=16
     - 1
     - 0.0117x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=32
     - 1
     - 0.0135x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=64
     - 1
     - 0.0135x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=128
     - 1
     - 0.0115x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=256
     - 1
     - 0.0110x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=512
     - 1
     - 0.0131x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=1024
     - 1
     - 0.0250x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=2048
     - 1
     - 0.0477x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=4096
     - 1
     - 0.0861x
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=1
     - 2
     - 0.1430x [0.1414, 0.1446]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=4
     - 2
     - 0.1444x [0.1401, 0.1487]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=16
     - 2
     - 0.1393x [0.1353, 0.1432]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=64
     - 2
     - 0.1451x [0.1423, 0.1479]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=256
     - 2
     - 0.1444x [0.1428, 0.1460]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=1024
     - 2
     - 0.1411x [0.1405, 0.1416]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=4096
     - 2
     - 0.1419x [0.1388, 0.1451]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=16384
     - 2
     - 0.1511x [0.1489, 0.1533]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=65536
     - 2
     - 0.1466x [0.1437, 0.1496]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=262144
     - 2
     - 0.1420x [0.1409, 0.1431]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=1048576
     - 2
     - 0.1452x [0.1440, 0.1463]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=4194304
     - 2
     - 0.1414x [0.1410, 0.1419]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=16777216
     - 2
     - 0.2103x [0.1799, 0.2407]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=67108864
     - 2
     - 0.2121x [0.1823, 0.2419]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=268435456
     - 2
     - 0.2094x [0.1789, 0.2400]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=1
     - 2
     - 0.2324x [0.2240, 0.2407]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=4
     - 2
     - 0.2325x [0.2232, 0.2417]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=16
     - 2
     - 0.2312x [0.2202, 0.2422]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=64
     - 2
     - 0.2434x [0.2115, 0.2753]
     - 0.994708x
     - 0
     - 0
   * - log_uniform n=64 scale=256
     - 2
     - 0.2320x [0.2233, 0.2406]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=1024
     - 2
     - 0.2333x [0.2217, 0.2450]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=4096
     - 2
     - 0.2292x [0.2200, 0.2385]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=16384
     - 2
     - 0.2324x [0.2253, 0.2394]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=65536
     - 2
     - 0.2313x [0.2235, 0.2390]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=262144
     - 2
     - 0.2307x [0.2219, 0.2395]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=1048576
     - 2
     - 0.2320x [0.2244, 0.2396]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=4194304
     - 2
     - 0.2318x [0.2229, 0.2407]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=16777216
     - 2
     - 0.2398x [0.2377, 0.2418]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=67108864
     - 2
     - 0.2459x [0.2367, 0.2551]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=268435456
     - 2
     - 0.2440x [0.2351, 0.2529]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=1
     - 2
     - 0.1779x [0.1768, 0.1791]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=4
     - 2
     - 0.1414x [0.1249, 0.1578]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=16
     - 2
     - 0.1833x [0.1692, 0.1975]
     - 0.999731x
     - 0
     - 0
   * - uniform n=64 scale=64
     - 2
     - 0.2488x [0.1793, 0.3182]
     - 0.995838x
     - 0
     - 0
   * - uniform n=64 scale=256
     - 2
     - 0.1778x [0.1744, 0.1812]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=1024
     - 2
     - 0.1770x [0.1742, 0.1799]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=4096
     - 2
     - 0.1764x [0.1754, 0.1774]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=16384
     - 2
     - 0.1773x [0.1748, 0.1797]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=65536
     - 2
     - 0.1777x [0.1774, 0.1779]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=262144
     - 2
     - 0.1784x [0.1779, 0.1788]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=1048576
     - 2
     - 0.1769x [0.1750, 0.1788]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=4194304
     - 2
     - 0.1766x [0.1731, 0.1800]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=16777216
     - 2
     - 0.1772x [0.1755, 0.1789]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=67108864
     - 2
     - 0.1779x [0.1750, 0.1809]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=268435456
     - 2
     - 0.1782x [0.1778, 0.1786]
     - 1.000000x
     - 0
     - 0
   * - bigint_approximate n=32
     - 8
     - 0.2413x [0.2370, 0.2494]
     - 1.000000x
     - 0
     - 0
   * - bounded_exact_grid n=64
     - 1
     - 0.0885x
     - 1.000000x
     - 0
     - 0
   * - bounded_impossible n=10
     - 1
     - 1.0756x
     - —
     - 1
     - 0
   * - duplicate_tiles n=256
     - 8
     - 0.0989x [0.0195, 0.3635]
     - 1.000000x
     - 0
     - 0
   * - height_limited_sprites n=64
     - 8
     - 0.1608x [0.1494, 0.1723]
     - 1.000000x
     - 0
     - 0
   * - large_height n=2
     - 1
     - 0.3451x
     - 1.000000x
     - 0
     - 0
   * - one_unit_improvement n=4
     - 1
     - 0.7936x
     - 1.000000x
     - 0
     - 0
   * - partial_impossible n=10
     - 1
     - 0.5124x
     - —
     - 0
     - 0
   * - width_limited_sprites n=64
     - 8
     - 0.1376x [0.1312, 0.1511]
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=1
     - 1
     - 0.3845x
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=10
     - 1
     - 0.2686x
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=40
     - 1
     - 0.0767x
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=100
     - 1
     - 0.1804x
     - 1.000000x
     - 0
     - 0
   * - squares n=1
     - 1
     - 0.3927x
     - 1.000000x
     - 0
     - 0
   * - squares n=10
     - 1
     - 0.3489x
     - 1.000000x
     - 0
     - 0
   * - squares n=40
     - 1
     - 0.0735x
     - 1.000000x
     - 0
     - 0
   * - squares n=100
     - 1
     - 0.1975x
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
     - 547 ns
     - 589 ns
     - 1.0756x
   * - area_aspect n=10 scale=1000 instance=0
     - 1.34 µs
     - 1.15 µs
     - 0.8575x
   * - log_uniform n=10 scale=1000 instance=5
     - 1.36 µs
     - 1.11 µs
     - 0.8198x
   * - area_aspect n=10 scale=1000 instance=4
     - 1.44 µs
     - 1.17 µs
     - 0.8128x
   * - area_aspect n=10 scale=1000 instance=1
     - 1.59 µs
     - 1.27 µs
     - 0.7975x
   * - one_unit_improvement n=4 instance=0
     - 904 ns
     - 717 ns
     - 0.7936x
   * - area_aspect n=10 scale=1000 instance=6
     - 1.52 µs
     - 1.2 µs
     - 0.7897x
   * - area_aspect n=10 scale=1000 instance=3
     - 1.68 µs
     - 1.31 µs
     - 0.7791x
   * - log_uniform n=10 scale=1000 instance=1
     - 1.71 µs
     - 1.33 µs
     - 0.7758x
   * - area_aspect n=20 scale=1000 instance=1
     - 2.92 µs
     - 2.24 µs
     - 0.7679x
   * - area_aspect n=20 scale=1000 instance=5
     - 2.74 µs
     - 2.07 µs
     - 0.7556x
   * - log_uniform n=10 scale=1000 instance=3
     - 1.85 µs
     - 1.38 µs
     - 0.7463x
   * - area_aspect n=20 scale=1000 instance=7
     - 3.06 µs
     - 2.27 µs
     - 0.7415x
   * - area_aspect n=10 scale=1000 instance=5
     - 1.58 µs
     - 1.14 µs
     - 0.7257x
   * - area_aspect n=20 scale=1000 instance=6
     - 4.03 µs
     - 2.82 µs
     - 0.7003x
   * - area_aspect n=20 scale=1000 instance=0
     - 2.94 µs
     - 1.97 µs
     - 0.6688x
   * - area_aspect n=40 scale=1000 instance=0
     - 9.05 µs
     - 5.91 µs
     - 0.6527x
   * - area_aspect n=10 scale=1000 instance=7
     - 1.86 µs
     - 1.2 µs
     - 0.6466x
   * - area_aspect n=40 scale=1000 instance=3
     - 9.58 µs
     - 5.73 µs
     - 0.5982x
   * - uniform n=10 scale=1000 instance=6
     - 6.98 µs
     - 4.12 µs
     - 0.5895x

