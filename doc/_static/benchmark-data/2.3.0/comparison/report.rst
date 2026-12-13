Matched benchmark comparison
============================

.. list-table::
   :header-rows: 1
   :class: benchmark-table

   * - Measurement
     - Identity
   * - Baseline library revision
     - 3cc6fbab6d8a28b74cb7a67a82b31d351f87025474d2c7c1c49574ee2bfbd160
   * - Candidate library revision
     - e94dccca128c035d8e7ffbf05f60d704959b278c9740350b3ab8a547cc67737c

Frozen corpus fingerprint: ``85521a70d71fad99adc7f3e968c305a7c0cf30eb07b873e83856d59da8828dff``.

Runtime ratios are candidate / baseline: values above one are slower.
Bounding-box area ratios above one mean a larger enclosing box for the same input.
Intervals resample independent inputs, not timing-loop iterations.
They do not account for systematic machine drift; repeat a comparison before
attributing a small difference to a code change.

Across 323 distinct timed inputs, the median runtime ratio is **0.9686x**.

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
     - 1.0227x [1.0036, 1.0436]
     - 1.000000x
     - 1
     - 0
   * - area_aspect n=20 scale=1000
     - 8
     - 0.9946x [0.9107, 1.0178]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=40 scale=1000
     - 8
     - 0.9706x [0.9453, 0.9838]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=80 scale=1000
     - 8
     - 0.9424x [0.9326, 0.9479]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=120 scale=1000
     - 8
     - 0.9993x [0.9718, 1.0264]
     - 1.000000x
     - 1
     - 0
   * - area_aspect n=160 scale=1000
     - 8
     - 0.9634x [0.9500, 0.9803]
     - 1.000000x
     - 1
     - 0
   * - area_aspect n=200 scale=1000
     - 8
     - 0.9545x [0.9478, 1.1523]
     - 1.000000x
     - 2
     - 0
   * - log_uniform n=10 scale=1000
     - 8
     - 0.9944x [0.9634, 1.0200]
     - 1.000000x
     - 1
     - 0
   * - log_uniform n=20 scale=1000
     - 8
     - 0.9672x [0.9297, 0.9913]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=40 scale=1000
     - 8
     - 0.9326x [0.8919, 0.9580]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=80 scale=1000
     - 8
     - 0.9883x [0.9779, 1.0005]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=120 scale=1000
     - 8
     - 1.1904x [0.9961, 1.2448]
     - 1.000000x
     - 6
     - 0
   * - log_uniform n=160 scale=1000
     - 8
     - 0.9855x [0.9465, 1.0180]
     - 1.000000x
     - 1
     - 0
   * - log_uniform n=200 scale=1000
     - 8
     - 0.9712x [0.9545, 0.9798]
     - 1.000000x
     - 0
     - 0
   * - uniform n=10 scale=1000
     - 8
     - 0.9535x [0.9054, 0.9605]
     - 1.000000x
     - 0
     - 0
   * - uniform n=20 scale=1000
     - 8
     - 0.9401x [0.9345, 0.9480]
     - 1.000000x
     - 0
     - 0
   * - uniform n=40 scale=1000
     - 8
     - 0.9818x [0.9795, 0.9859]
     - 1.000000x
     - 0
     - 0
   * - uniform n=80 scale=1000
     - 8
     - 0.9717x [0.9701, 0.9796]
     - 1.000000x
     - 0
     - 0
   * - uniform n=120 scale=1000
     - 8
     - 0.7129x [0.6847, 0.8424]
     - 0.986905x
     - 0
     - 0
   * - uniform n=160 scale=1000
     - 8
     - 0.7363x [0.6748, 0.7861]
     - 0.984543x
     - 0
     - 0
   * - uniform n=200 scale=1000
     - 8
     - 0.7725x [0.7213, 0.8038]
     - 0.984904x
     - 0
     - 0
   * - pathology_guardrail n=10 scale=1000000
     - 8
     - 0.9421x [0.9022, 0.9660]
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=1
     - 1
     - 0.9141x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=2
     - 1
     - 0.9409x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=4
     - 1
     - 0.9269x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=8
     - 1
     - 0.9468x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=16
     - 1
     - 1.0093x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=32
     - 1
     - 0.9759x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=64
     - 1
     - 0.9578x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=128
     - 1
     - 0.9690x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=256
     - 1
     - 0.9637x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=512
     - 1
     - 0.9105x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=1024
     - 1
     - 0.9159x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=2048
     - 1
     - 0.9787x
     - 1.000000x
     - 0
     - 0
   * - thin_pathology n=10 parameter=4096
     - 1
     - 0.9737x
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=1
     - 2
     - 0.9564x [0.9297, 0.9831]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=4
     - 2
     - 0.9251x [0.9164, 0.9339]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=16
     - 2
     - 0.9118x [0.8803, 0.9434]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=64
     - 2
     - 0.9225x [0.8985, 0.9466]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=256
     - 2
     - 0.9490x [0.9459, 0.9521]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=1024
     - 2
     - 0.8945x [0.8625, 0.9265]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=4096
     - 2
     - 0.9201x [0.8936, 0.9465]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=16384
     - 2
     - 0.9493x [0.9025, 0.9961]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=65536
     - 2
     - 0.9164x [0.8622, 0.9706]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=262144
     - 2
     - 0.9281x [0.9062, 0.9501]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=1048576
     - 2
     - 0.9302x [0.9006, 0.9598]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=4194304
     - 2
     - 0.9304x [0.9118, 0.9490]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=16777216
     - 2
     - 0.9438x [0.9169, 0.9708]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=67108864
     - 2
     - 0.9583x [0.9484, 0.9681]
     - 1.000000x
     - 0
     - 0
   * - area_aspect n=64 scale=268435456
     - 2
     - 0.9553x [0.9499, 0.9606]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=1
     - 2
     - 0.9925x [0.9782, 1.0068]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=4
     - 2
     - 1.0109x [1.0089, 1.0129]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=16
     - 2
     - 1.0070x [1.0005, 1.0135]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=64
     - 2
     - 0.9816x [0.9806, 0.9825]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=256
     - 2
     - 1.0105x [1.0070, 1.0140]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=1024
     - 2
     - 0.9951x [0.9876, 1.0025]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=4096
     - 2
     - 0.9905x [0.9830, 0.9979]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=16384
     - 2
     - 0.9928x [0.9884, 0.9972]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=65536
     - 2
     - 1.0001x [0.9929, 1.0073]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=262144
     - 2
     - 0.9909x [0.9834, 0.9983]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=1048576
     - 2
     - 0.9843x [0.9812, 0.9873]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=4194304
     - 2
     - 1.0008x [0.9903, 1.0112]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=16777216
     - 2
     - 1.0051x [0.9897, 1.0204]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=67108864
     - 2
     - 1.0033x [0.9954, 1.0112]
     - 1.000000x
     - 0
     - 0
   * - log_uniform n=64 scale=268435456
     - 2
     - 0.9953x [0.9851, 1.0055]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=1
     - 2
     - 0.9887x [0.9755, 1.0018]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=4
     - 2
     - 0.9888x [0.9781, 0.9995]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=16
     - 2
     - 0.9842x [0.9811, 0.9874]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=64
     - 2
     - 0.9890x [0.9857, 0.9923]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=256
     - 2
     - 0.9871x [0.9865, 0.9876]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=1024
     - 2
     - 0.9808x [0.9803, 0.9813]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=4096
     - 2
     - 0.9824x [0.9798, 0.9850]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=16384
     - 2
     - 0.9859x [0.9811, 0.9906]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=65536
     - 2
     - 0.9844x [0.9823, 0.9866]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=262144
     - 2
     - 0.9824x [0.9783, 0.9864]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=1048576
     - 2
     - 0.9840x [0.9786, 0.9894]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=4194304
     - 2
     - 0.9795x [0.9768, 0.9823]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=16777216
     - 2
     - 0.9808x [0.9804, 0.9811]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=67108864
     - 2
     - 0.9899x [0.9874, 0.9924]
     - 1.000000x
     - 0
     - 0
   * - uniform n=64 scale=268435456
     - 2
     - 0.9961x [0.9957, 0.9966]
     - 1.000000x
     - 0
     - 0
   * - bigint_approximate n=32
     - 8
     - 0.9564x [0.9398, 0.9652]
     - 1.000000x
     - 0
     - 0
   * - bounded_exact_grid n=64
     - 1
     - 0.9913x
     - 1.000000x
     - 0
     - 0
   * - bounded_impossible n=10
     - 1
     - 0.9867x
     - —
     - 0
     - 0
   * - duplicate_tiles n=256
     - 8
     - 0.4454x [0.1896, 0.8126]
     - 1.000000x
     - 1
     - 0
   * - height_limited_sprites n=64
     - 8
     - 0.8739x [0.8442, 0.8781]
     - 1.000000x
     - 0
     - 0
   * - large_height n=2
     - 1
     - 0.9440x
     - 1.000000x
     - 0
     - 0
   * - one_unit_improvement n=4
     - 1
     - 1.1127x
     - 1.000000x
     - 1
     - 0
   * - partial_impossible n=10
     - 1
     - 0.9930x
     - —
     - 0
     - 0
   * - width_limited_sprites n=64
     - 8
     - 0.9084x [0.8997, 0.9308]
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=1
     - 1
     - 0.9400x
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=10
     - 1
     - 0.9384x
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=40
     - 1
     - 0.9906x
     - 1.000000x
     - 0
     - 0
   * - fixed_perimeter n=100
     - 1
     - 0.8482x
     - 0.958254x
     - 0
     - 0
   * - squares n=1
     - 1
     - 0.9344x
     - 1.000000x
     - 0
     - 0
   * - squares n=10
     - 1
     - 1.0241x
     - 1.000000x
     - 0
     - 0
   * - squares n=40
     - 1
     - 0.9274x
     - 1.000000x
     - 0
     - 0
   * - squares n=100
     - 1
     - 0.7869x
     - 0.978664x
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
   * - log_uniform n=120 scale=1000 instance=3
     - 2.36 ms
     - 3.08 ms
     - 1.3024x
   * - duplicate_tiles n=256 instance=5
     - 164 µs
     - 210 µs
     - 1.2851x
   * - log_uniform n=120 scale=1000 instance=0
     - 4.28 ms
     - 5.42 ms
     - 1.2666x
   * - area_aspect n=120 scale=1000 instance=2
     - 1.66 ms
     - 2.08 ms
     - 1.2588x
   * - area_aspect n=160 scale=1000 instance=6
     - 3.27 ms
     - 4.1 ms
     - 1.2530x
   * - log_uniform n=120 scale=1000 instance=2
     - 3.72 ms
     - 4.55 ms
     - 1.2231x
   * - area_aspect n=200 scale=1000 instance=2
     - 7.85 ms
     - 9.52 ms
     - 1.2125x
   * - log_uniform n=120 scale=1000 instance=1
     - 3.22 ms
     - 3.84 ms
     - 1.1932x
   * - log_uniform n=120 scale=1000 instance=5
     - 3.77 ms
     - 4.48 ms
     - 1.1877x
   * - area_aspect n=200 scale=1000 instance=3
     - 7.49 ms
     - 8.63 ms
     - 1.1523x
   * - log_uniform n=160 scale=1000 instance=1
     - 10.4 ms
     - 11.7 ms
     - 1.1333x
   * - one_unit_improvement n=4 instance=0
     - 694 ns
     - 772 ns
     - 1.1127x
   * - log_uniform n=120 scale=1000 instance=4
     - 7.09 ms
     - 7.86 ms
     - 1.1072x
   * - area_aspect n=10 scale=1000 instance=0
     - 1.06 µs
     - 1.13 µs
     - 1.0666x
   * - log_uniform n=10 scale=1000 instance=1
     - 1.32 µs
     - 1.39 µs
     - 1.0515x
   * - area_aspect n=10 scale=1000 instance=1
     - 1.24 µs
     - 1.3 µs
     - 1.0436x
   * - log_uniform n=40 scale=1000 instance=5
     - 63.6 µs
     - 65.8 µs
     - 1.0340x
   * - area_aspect n=10 scale=1000 instance=2
     - 1.46 µs
     - 1.51 µs
     - 1.0322x
   * - area_aspect n=10 scale=1000 instance=6
     - 1.23 µs
     - 1.27 µs
     - 1.0318x
   * - area_aspect n=20 scale=1000 instance=7
     - 2.25 µs
     - 2.31 µs
     - 1.0282x
