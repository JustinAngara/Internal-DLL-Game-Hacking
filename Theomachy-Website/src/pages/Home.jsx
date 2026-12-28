import { Link } from 'react-router-dom';
import styled from 'styled-components';
import { services } from '../data/services.js';
import SectionHeading from '../components/SectionHeading.jsx';
import RegisterRow from '../components/RegisterRow.jsx';
import Pipeline from '../components/Pipeline.jsx';

const Hero = styled.section`
  padding-block: var(--sp-7) var(--sp-9);
  border-bottom: 1px solid var(--line);
  margin-bottom: var(--sp-8);
`;

const Kicker = styled.p`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.22em;
  text-transform: uppercase;
  color: var(--bronze);
  margin-bottom: var(--sp-5);
`;

const Title = styled.h1`
  font-family: var(--font-display);
  font-weight: 400;
  font-size: var(--text-3xl);
  line-height: 1.02;
  letter-spacing: -0.025em;
  max-width: 18ch;
  color: var(--paper);

  em {
    font-style: italic;
    color: var(--bronze-bright);
  }
`;

const Standfirst = styled.p`
  margin-top: var(--sp-6);
  max-width: 58ch;
  font-size: var(--text-md);
  line-height: var(--leading-snug);
  color: var(--paper-dim);
`;

const Actions = styled.div`
  margin-top: var(--sp-7);
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: var(--sp-5);
`;

const Primary = styled(Link)`
  display: inline-flex;
  align-items: center;
  font-family: var(--font-mono);
  font-size: var(--text-sm);
  letter-spacing: 0.04em;
  color: var(--ink);
  background: var(--bronze);
  padding: var(--sp-3) var(--sp-5);
  border-radius: var(--radius);
  border: 1px solid var(--bronze);
  transition: background-color var(--dur) var(--ease),
    border-color var(--dur) var(--ease);

  &:hover {
    background: var(--bronze-bright);
    border-color: var(--bronze-bright);
  }
`;

const Secondary = styled(Link)`
  font-family: var(--font-mono);
  font-size: var(--text-sm);
  letter-spacing: 0.02em;
  color: var(--paper-dim);
  transition: color var(--dur) var(--ease);

  &:hover {
    color: var(--bronze-bright);
  }
`;

const Section = styled.section`
  padding-block: var(--sp-7);

  & + & {
    border-top: 1px solid var(--line);
  }
`;

const PipelineWrap = styled.div`
  margin-top: var(--sp-6);
`;

const Register = styled.div`
  margin-top: var(--sp-4);
`;

const Home = () => (
  <>
    <Hero>
      <Kicker>The service architecture</Kicker>
      <Title>
        Seven services, <em>one</em> protected line from server to running
        module.
      </Title>
      <Standfirst>
        Theomachy is the reference for a system of seven components: a server
        that authorizes and delivers a build, a client that fetches and loads it,
        the module it runs, the anti-cheat it is tested against, the harness that
        keeps it honest, and the kernel driver beneath them. This is what each one
        does, and how they connect.
      </Standfirst>
      <Actions>
        <Primary to="/services">Browse the services</Primary>
        <Secondary to="/architecture">How they connect →</Secondary>
      </Actions>
    </Hero>

    <Section>
      <SectionHeading
        index="00"
        eyebrow="The delivery line"
        title="A build crosses four services, server to target."
        lede="Nothing is trusted that has not been granted. Each step releases only what the next is allowed to hold."
        as="h2"
      />
      <PipelineWrap>
        <Pipeline />
      </PipelineWrap>
    </Section>

    <Section>
      <SectionHeading
        index="01"
        eyebrow="The services"
        title="All seven, and what each one does."
        as="h2"
      />
      <Register>
        {services.map((service) => (
          <RegisterRow key={service.slug} service={service} />
        ))}
      </Register>
    </Section>
  </>
);

export default Home;
