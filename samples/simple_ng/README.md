
---


# EtherCAT Round-Trip Latency Demo

The **simple_ng** application measures **round-trip communication latency** between the EtherCAT master and connected slaves.

---

## Overview

This demo:
- Configures EtherCAT slaves automatically.
- Measures master-slave-master latency.
- Reports minimum, maximum, and average round-trip times.

---

## CLI Usage

```bash
simpleng
```

## Example Output

```bash

> simpleng
Initializing SOEM on 'eth0'... In evaluation versions, SOEM will run for 120 minutes only.
Ethernet connection manager initialized.
>
> SUCCESS
done
Finding autoconfig slaves... 3 slaves found
Sequential mapping of I/O... mapped 27O+27I bytes from 1 segments
Configuring distributed clock... done
Waiting for all slaves in safe operational... done
Send a roundtrip to make outputs in slaves happy... done
Setting operational state... all slaves are now operational
Iteration 1000:   153 usec  WKC 9  T: 3348282501119931360
Roundtrip time (usec): min 151 max 174
Requesting init state on all slaves... done
Close socket... done

```