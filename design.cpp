/*
 * Distributed Blob Storage Design:
 *
 * Initial design: Replication is executed on the client.
 *
 * Cost:
 * The cost of this design is, client will be slow for large files.
 * More network bandwidth on the client side, as it executes the
 * replication(copies of the same chunk to primary and replicas).
 *
 * But for now this works, and is a good starting point for this system.
 *
 *
 * Entities:
 * 	Client, MetadataServer, ChunkServers
 *
 * Flow:
 * 	Write:
 * 		1. Client makes a write request to metadata server, with
 * filename, filesize.
 *
 * 		2. Metadata does some processing (chunk calculation, chunk
 * 		placement, etc,.) and returns certain data to the client on
 * 		how/where to reach the chunk servers(both primary and the
 * 		replicas) for the write.
 *
 * 		3. Client then directly writes the chunks to the chunk servers.
 *
 *              4. If replication factor is 3, the client sends a chunk to the
 * 		primary and replicas. Once all the write is done, client makes a
 * 		commit request, to the metadata server, and only then, the write
 * 		becomes visible.
 *
 * 	Read:
 * 		1. Client makes a read request to the metadata server with the
 * 		filename.
 *
 * 		2. Metadata server finds where the chunks are stored for this
 * 		file, and returns certain data on how to reach the chunkservers.
 *
 * 		3. Client then reads the chunks parallely from the replicas.
 *
 * TODO:
 * Metadata server maintains a kv store, for keeping track of the data.
 * The data model/schema (what and how we actually store in the metadata server)
 * is yet to be decided. The protocol on top of tcp is yet to be decided.
 *
 * Actual storage layer, what happens when the chunkservers receive the chunk,
 * is yet to be decided.
 *
 * What happens when a chunk fails during the write ? The client retries with
 * some limits. After certain limits, and if still not able to reach the
 * chunkserver, client makes a request to the metadata server, and metadata
 * server can check and declare the chunkserver as dead, and assign or do some
 * chunk placement logic. Or for now just fail the full write, and retry with
 * new chunk placement request from the metadata server(but lots of wasted work,
 * if the file is huge and only 1 chunk write is failing, while all others
 * passed) ? Will think about this more.
 *
 *
 * Lots more to design, and improve this above design as well.
 *
 * Will get into the nitty gritty details of the above approach tomorrow.
 *
 *
 * Phase 2 will be to move the replication cost from the client to the
 * chunkservers. Im thinking about chain replication. Will think about this
 * more, when we get to it.
 *
 *
 *
 *
 *
 * */
