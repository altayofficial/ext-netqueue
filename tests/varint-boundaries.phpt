--TEST--
add() prefixes packets with the same varint lengths PacketBatch::encodeRaw() writes
--FILE--
<?php
require __DIR__ . '/reference.inc';

use altay\netqueue\PacketQueue;

foreach([0, 1, 127, 128, 16383, 16384, 2097151, 2097152] as $length){
	$packet = str_repeat("\xab", $length);
	$queue = new PacketQueue();
	$queue->add($packet);
	$batch = $queue->take();
	var_dump($length . " " . ($batch === reference_batch([$packet]) ? "ok" : "MISMATCH"));
}
?>
--EXPECT--
string(4) "0 ok"
string(4) "1 ok"
string(6) "127 ok"
string(6) "128 ok"
string(8) "16383 ok"
string(8) "16384 ok"
string(10) "2097151 ok"
string(10) "2097152 ok"
