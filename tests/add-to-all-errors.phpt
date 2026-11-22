--TEST--
addToAll() rejects bad elements before touching any queue
--FILE--
<?php
use altay\netqueue\PacketQueue;

$a = new PacketQueue();

try{
	PacketQueue::addToAll([$a, new stdClass], ["x"]);
}catch(TypeError $e){
	echo $e->getMessage(), "\n";
}
try{
	PacketQueue::addToAll([$a], ["x", 1]);
}catch(TypeError $e){
	echo $e->getMessage(), "\n";
}
var_dump(count($a), $a->getByteLength());
?>
--EXPECT--
altay\netqueue\PacketQueue::addToAll(): Argument #1 ($queues) must be an array of altay\netqueue\PacketQueue, stdClass given in the array
altay\netqueue\PacketQueue::addToAll(): Argument #2 ($packets) must be an array of string, int given in the array
int(0)
int(0)
