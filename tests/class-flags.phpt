--TEST--
PacketQueue is final, has no dynamic properties and can't be serialized
--FILE--
<?php
use altay\netqueue\PacketQueue;

$class = new ReflectionClass(PacketQueue::class);
var_dump($class->isFinal(), $class->implementsInterface(Countable::class));

$queue = new PacketQueue();
try{
	$queue->foo = 1;
}catch(Error $e){
	echo $e->getMessage(), "\n";
}
try{
	serialize($queue);
}catch(Exception $e){
	echo $e->getMessage(), "\n";
}
?>
--EXPECT--
bool(true)
bool(true)
Cannot create dynamic property altay\netqueue\PacketQueue::$foo
Serialization of 'altay\netqueue\PacketQueue' is not allowed
