--TEST--
Clones are independent, clear() drops everything
--FILE--
<?php
use altay\netqueue\PacketQueue;

$a = new PacketQueue();
$a->add("one");
$b = clone $a;
$b->add("two");
var_dump(count($a), count($b));

$a->clear();
var_dump(count($a), $a->getByteLength(), $a->take() === "");
var_dump(strlen($b->take()));

$empty = clone new PacketQueue();
var_dump(count($empty), $empty->take() === "");
?>
--EXPECT--
int(1)
int(2)
int(0)
int(0)
bool(true)
int(8)
int(0)
bool(true)
