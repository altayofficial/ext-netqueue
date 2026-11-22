<?php

//what PacketBatch::encodeRaw() writes, without depending on the protocol library
function reference_varint(int $value) : string{
	$out = "";
	while(($value & ~0x7f) !== 0){
		$out .= chr(($value & 0x7f) | 0x80);
		$value >>= 7;
	}
	return $out . chr($value);
}

/** @param string[] $packets */
function reference_batch(array $packets) : string{
	$out = "";
	foreach($packets as $packet){
		$out .= reference_varint(strlen($packet)) . $packet;
	}
	return $out;
}
