import styled from 'styled-components';
import SectionHeading from '../components/SectionHeading.jsx';

const Page = styled.section`
  padding-top: var(--sp-2);
`;

const Prose = styled.div`
  max-width: var(--measure);

  p {
    color: var(--paper-dim);
    margin-bottom: var(--sp-4);
  }
`;

const Lede = styled.p`
  font-size: var(--text-md);
  line-height: var(--leading-snug);
  color: var(--paper);
  margin-bottom: var(--sp-6);
`;

const Subhead = styled.h2`
  font-family: var(--font-display);
  font-size: var(--text-lg);
  font-weight: 500;
  color: var(--paper);
  margin-top: var(--sp-7);
  margin-bottom: var(--sp-4);
`;

const About = () => (
  <Page>
    <SectionHeading eyebrow="About" title="What Theomachy is." as="h1" />

    <Prose>
      <Lede>
        Theomachy is an internal reference for a single system: a protected
        build-delivery pipeline, the anti-cheat it is tested against, the harness
        that keeps it honest, and the kernel driver beneath it.
      </Lede>
      <p>
        It exists to make the shape of that system legible — what each component
        is responsible for, where the trust boundaries sit, and how a build moves
        from a sealed release on the server to a running module in the target
        without ever being handed more than it has earned.
      </p>

      <Subhead>How it fits together</Subhead>
      <p>
        Four components form the delivery line. Themis is the server that
        authorizes and releases a build; Aegis is the client that performs the
        handshake and fetches it; Hermes loads it into the target in memory; and
        Neoptolemus is the module that then runs. The line is server-authoritative
        and fail-closed — every step releases only what the next is allowed to
        hold.
      </p>
      <p>
        Three more sit outside that line. Argus is the anti-cheat the system is
        measured against, Hygieia is the test harness that drives the real
        binaries, and Erebus is the kernel-mode driver that handles what cannot run
        in user space.
      </p>

      <Subhead>On the record</Subhead>
      <p>
        This is personal, educational security-research work. The emphasis here is
        architecture: boundaries, state, and the discipline of a fail-closed design
        — not operational guidance against any particular target.
      </p>
    </Prose>
  </Page>
);

export default About;
