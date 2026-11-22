--TEST--
take() returns the batch, empties the queue, and the queue can be reused
--FILE--
<?php
require __DIR__ . '/reference.inc';

use altay\netqueue\PacketQueue;

$queue = new PacketQueue();
var_dump($queue->take() === "");
var_dump(count($queue), $queue->getByteLength());

$packets = ["a", "", str_repeat("b", 300), "\x00\x01\x02"];
foreach($packets as $packet){
	$queue->add($packet);
}
var_dump(count($queue), $queue->count(), $queue->getByteLength() === strlen(reference_batch($packets)));
var_dump($queue->take() === reference_batch($packets));
var_dump(count($queue), $queue->getByteLength(), $queue->take() === "");

$queue->add("again");
var_dump($queue->take() === reference_batch(["again"]));
?>
--EXPECT--
bool(true)
int(0)
int(0)
int(4)
int(4)
bool(true)
bool(true)
int(0)
int(0)
bool(true)
bool(true)
