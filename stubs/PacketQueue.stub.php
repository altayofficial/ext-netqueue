<?php

/**
 * @generate-class-entries
 * @generate-legacy-arginfo 80300
 */

namespace altay\netqueue;

/**
 * @strict-properties
 * @not-serializable
 */
final class PacketQueue implements \Countable{
	public function __construct(){}

	/**
	 * Appends an encoded packet, prefixed with its length as an unsigned varint.
	 */
	public function add(string $packet) : void{}

	/**
	 * Appends every packet to every queue. The prefixed bytes are only built once, so this is the cheap way to send
	 * the same packets to lots of sessions.
	 *
	 * @param PacketQueue[] $queues
	 * @param string[]      $packets
	 */
	public static function addToAll(array $queues, array $packets) : void{}

	/**
	 * Returns the number of packets in the queue.
	 */
	public function count() : int{}

	/**
	 * Returns the size of the batch take() would return, in bytes.
	 */
	public function getByteLength() : int{}

	/**
	 * Returns the queued packets as a batch payload, the same bytes PacketBatch::encodeRaw() would write, and empties
	 * the queue.
	 */
	public function take() : string{}

	/**
	 * Drops everything in the queue.
	 */
	public function clear() : void{}
}
