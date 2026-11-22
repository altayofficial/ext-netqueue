--TEST--
addToAll() appends the same packets to every queue, after whatever each queue already had
--FILE--
<?php
require __DIR__ . '/reference.inc';

use altay\netqueue\PacketQueue;

$a = new PacketQueue();
$b = new PacketQueue();
$a->add("first");

$packets = ["x", str_repeat("y", 200)];
PacketQueue::addToAll([$a, 7 => $b, $a], $packets);

var_dump(count($a), count($b));
var_dump($a->take() === reference_batch(["first", ...$packets, ...$packets]));
var_dump($b->take() === reference_batch($packets));

PacketQueue::addToAll([], $packets);
PacketQueue::addToAll([$a, $b], []);
var_dump(count($a), count($b));
?>
--EXPECT--
int(5)
int(2)
bool(true)
bool(true)
int(0)
int(0)
